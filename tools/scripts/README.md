# tools/scripts

Run from the repo root (`python tools/scripts/<x>.py`). Most are driven by `make` targets; the target is
listed where one exists.

`common.py` holds what every script needs: repo paths (`ROOT`, `BUILD`, `CONFIG`, `SYMBOLS`, `SRC`,
`INCLUDE`, `SDK_MAPPINGS`, `GAP_O`, `GAP_S`), binutils names (`OBJDUMP`/`NM`/`READELF`, env-overridable),
`die`, `load_json` (`-` = stdin), `sdk_mappings()`, `game_sources()`, `objdiff_target()`, and
`read_symbols()` (parses any `symbols.txt` into `Symbol(name, kind, attrs, addr, size, tail)`).

| Workflow | Scripts |
|---|---|
| Build glue | `fix_deps`, `gen_objdiff`, `setup_tools` |
| Delink / link | `gen_delinks`, `check_relocs`, `link_rom`, `patch_lcf` |
| Scoring / progress | `obj_match`, `build_todo`, `decmp_report`, `call_graph`, `data_catalog` |
| Naming | `sync_renames`, `apply_sdk_mappings`, `struct_offsets`, `data_syms`, `static_names` |
| Per-function matching | `fn_diff`, `grind`, `rank_diff`, `asm_smell`, `../permuter/extract_target_asm` |
| SDK identification | `sdk_propose`, `sdk_compile_audit` |
| TU scouting | `tu_cluster` |
| ROM data | `uncomp` |

---

## Build glue

### fix_deps.py
Rewrites mwcc `.d` files to POSIX paths (`C:\x\y.h` → `/c/x/y.h`) so make can include them. Idempotent;
missing file is silent. Called by the compile rule (`FIXDEP`).
`fix_deps.py FILE.d...`

### gen_objdiff.py
Prints `objdiff.json`. Game units come from each `arm9/src` file's `// objdiff-target:` comment (a file with
`#pragma section ITCM` code carries a second line for the ITCM gap → second unit `main/x@itcm_1`); SDK units
from `objdiff_units` in `config/sdk_mappings.json` (a `"prebuilt"` entry points at an archive member
extracted to `build/prebuilt/`). A game file without the comment is warned about and
**never diffed**. Driven by the `objdiff.json` make target (gated on a clean compile).

### split_tcm.py
Writes objdiff base objects into `build/split/` for every unit whose object has TCM sections or a
code-flagged data-only section (`x.o` main part, `x@itcm_1.o` TCM part; the list is the `build/split/`
base paths in `objdiff.json`, chosen by `objdiff_base()`), patching section headers only; `make all` runs it, and
`split_tcm.py --keep main|itcm|dtcm SRC DST` does one object.

### setup_tools.py
Builds dsd via `cargo install` at the commit in `tools/dsd.pin` (Rust ≥ 1.85). Currency is decided by
`tools/.dsd.stamp`, never `--version` (always prints `0.11.0`). `make tools`.
`setup_tools.py [--check] [--force]` — `--check` never builds; exit 1 if stale.

---

## Delink / link

### gen_delinks.py
Rewrites each module's `delinks.txt` file entries from the `// objdiff-target:` scan; ranges from each TU's
compiled `.o` symbols resolved through `symbols.txt`. The section table header is kept verbatim.
`make delink-config` (`DELINK_ARGS`).
`gen_delinks.py [--dry-run] [-v] [--sections .text,.bss] [--with-data] [--strict]`
- Not part of `diff`/`progress`: a carve moves targets out of the gap and `obj_match` then reports 0/0.
- Writes only on change (mtime drives the delink stamp); entries for unbuilt objects are preserved.
- COMDAT symbols (bind 13) don't own ranges. Warns on overruns and gaps larger than alignment padding.
- Warns when an object's section lands in a module section of another kind (`.rodata` range inside the ROM's
  `.data`): the original wasn't `const`. dsd allows one range per section name per file, so fix the source.
- Exit 1 on UNPLACED only with `--strict`; 2 on bad args.

### check_relocs.py
Delink-faithfulness check: `bl`/`blx` to another symbol with no relocation in `build/delinks/*.o`.
`make check-relocs` (after `make delinks`). Exit 1 on any hit.
- Fix with `from:0x<addr> kind:arm_call to:0x<target> module:<mod>` in that module's `relocs.txt`.
- Plain `b`/`b<cond>`, self-calls and cross-module calls (`sym+0xfff…`) are skipped by design.

### link_rom.py
Relinks and byte-compares with the ROM: `gen_delinks --with-data` → `dsd delink` → `dsd lcf` → `patch_lcf`
→ `mwldarm`, then compares `build/link/build/*.bin` against `extract/`. `make link`.
`link_rom.py [-v] [--keep-carve] [--strict]`
- On exit restores every `delinks.txt`, wipes `build/delinks/` (dsd never deletes stale gap objects, so the
  carve's `_dsd_gap@main_N.o` used to linger and clobber `main_7.o`) and re-delinks; the stamp stays absent so
  the next `make delinks` also redoes `dis`. `--keep-carve` leaves the carve (then `make progress` reports 0/0).
- Mismatches are reported, not fatal, unless `--strict`.

### patch_lcf.py
Injects `SDK_MAIN_ARENA_LO`, `SDK_AUTOLOAD_*`, `SDK_IRQ_STACKSIZE`, `SDK_SYS_STACKSIZE` at the top of
`SECTIONS`; `dsd lcf` omits them and mwldarm would silently resolve them to 0. Idempotent. `link_rom`
imports `patch()`.
`patch_lcf.py build/arm9.lcf`

---

## Scoring / progress

### obj_match.py — the final arbiter
Reloc-aware byte match of every `objdiff.json` unit vs the delinked target: words compared with relocated
bits masked, each reloc compared as (kind, symbol, addend), section-relative relocs and reloc-less branches
resolved to symbols first. **100.00% = identical after linking**; any real diff caps at 99.99%. Also scores
homed data objects; a duplicated data name (same `static` in two TUs) is scored against every same-named
target and the best unclaimed one kept. A source/target section-class mismatch (`.bss` vs `.data`, e.g. a
missing initializer) is status `section`, never a pass. Untyped size-0 global symbols in an executable section (hand-asm archive members) are
sized to the next symbol or section end.
A unit scores only the part of its object in its target's module: `.itcm*`/`.dtcm*` sections pair with an
`_dsd_gap@itcm_*`/`dtcm_*` target, everything else with a non-TCM one (one source = two units, `name@itcm_1`);
a unit whose first/only target is a TCM gap (no `@` in its name) is placed there whole, `.text` and pragma'd
variables alike (an Autoload object, e.g. `arm9/src/itcm/*`).
`obj_match.py [--config objdiff.json] [--out -|FILE] [--unit main/X ...] [--text] [-v]`
- `make progress` (piped into `build_todo`), `make obj-match [UNIT=main/X] [OBJ_MATCH_ARGS=-v]`.
- Output: objdiff-report-shaped JSON plus `objects` (data status) and per-function `section`. Exit 0; 2 on
  setup error.
- `-v`: skipped units, compiled functions absent from the target, and `NAME` lines (bytes match but source
  and `symbols.txt` disagree on a cross-TU name → rename candidate).
- Data status: `ok`; `pad` (zero tail that fits the next object's alignment); `zeros` (zero tail too long —
  undeclared content); `short` (non-zero tail); `over` (target symbols inside the object — re-anchor with
  `add:`); `diff`. COMDAT objects (bind 13, RTTI) are byte-checked but never owned.
- Duplicate target names: a pair already matched by another unit is never reused; if two units compile the
  same static, the loser's row is dropped.
- Anonymous `@N` objects (string literals, dtor-chain nodes, static tables) pair through relocs: when a
  100%-matching function/object relocates to `@N` where the target has `data_x`, `@N` is scored as `data_x`
  (row carries `source_name`); iterated, so `@N` tables reached only from other `@N` data pair too.

### decmp_report.py
objdiff-schema report for decmp.dev from obj_match scores. Denominator = every function/data object in
every CURRENT gap (`asm/_dsd_gap@*.s` decides which `build/delinks` objects count; stale ones are
ignored), so undecompiled code counts against progress; scores dedupe per target symbol, so `main`
equals `main_7_todo.md`. Categories: `game`/`sdk` (sdk = resident address in `sdk_mappings.json`) plus
one per module (`main`, `itcm`, `dtcm`, `ovNNN`; a unit's module = its objdiff.json `target_path`).
Unowned functions go in `<module>/_undecompiled[_sdk]` pseudo-units (excluded from unit counts).
Matched data = homed objects with status `ok`/`pad`. COMDAT (RTTI) counts when any emitting unit scores it; owner = the unit homing its `_ZTV`, else the first emitter by name.
`obj_match.py | decmp_report.py --report - -o FILE` = `make report [REPORT=progress/report.json]`.
The committed `progress/report.json` is what `.github/workflows/progress.yml` uploads (no CI build).

### build_todo.py
Writes `<target>_todo.md`: per gap function address, lines, distinct `data_*` refs, unit, match %, game/SDK
kind, plus a data-objects section from obj_match `objects`.
`obj_match.py | build_todo.py main_7 --report - [--sort match|address|globals|lines] [--desc] [--data-notes] [--out-md F] [--asm F]`
- `make progress` (`TODO_ARGS`; `DATA_NOTES=1` → `--data-notes`) writes one per `TODO_TARGETS` (`main_7 itcm_1`);
  `make progress-objdiff` (no data section).
- Default sort is match descending; other keys ascending; `--desc` flips. Ties by address.
- "In progress" counts game functions only; SDK membership from `config/sdk_mappings.json`.
- `asm_smell --sweep` reads its "matched" set from this file — fresh only after `make progress`.

### call_graph.py
Mermaid call graph `<target>_callgraph.mmd`. Default: touched functions (have a match %) plus one frontier
layer of untouched callees (what to tackle next). Colour = match % bucket; shape = game / SDK / leaf /
callee frontier (parallelogram) / caller frontier (reverse parallelogram).
`make callgraph [CALLGRAPH_ARGS=...]`, or `obj_match.py | call_graph.py main_7 --report - -o out.mmd [flags]`
- `--all` everything expanded; `--touched-only` no frontier; `--callers` add untouched callers;
  `--root F [--depth N]` subtree (exit 1 if F absent; with `--callers` adds F's direct callers);
  `--undone`, `--leaves`, `--game-only`, `--connected-only`; `--max-nodes` (600) warns.

### data_catalog.py
Catalog of every named gap data symbol per section: address, extent (distance to next symbol), reloc ref
count across all modules; flags 0-ref and "small, few refs" symbols (likely fake delinker aliases).
`data_catalog.py [--gap asm/_dsd_gap@main_7.s] [-o main_7_data.md] [--query NAME|0xADDR]`
- Main module only; `-o` is repo-root relative. `build_todo` imports its parsers.
- `--owners [--report om.json]`: owner census of unhomed objects → `build/main_7_owners.md`. Per object:
  nearest homed (code-bearing) neighbours, the `.text` window they bracket, window∩referencers, all refs
  (code unit / `` `sym`@unit `` from data / `ovNNN`, interior `+0x..`). Runs obj_match if no report.
  Spans skip `__sinit_*` (`.init`) and any function emitted by >1 unit (header inlines, thunks).
  `**INVERTED**` = neighbours' `.text` order contradicts layout: a mis-homed/mis-identified neighbour.
- `--dump NAME|0xADDR [--width 1|2|4] [--per-line N]`: ROM contents as a C initializer; reloc'd words
  print as `&sym + 0x..`, leftover bytes as a trailing comment.

---

## Naming

### sync_renames.py
Copies mwcc's real mangled names from compiled game `.o` files into each module's `symbols.txt` so objdiff
pairs them. Runs inside `make diff`/`make progress`; standalone `make sync-names` (`SYNC_ARGS`).
`sync_renames.py [--dry-run] [--strict] [-v]`
- Address comes from a `func_<addr>`/`data_<addr>`/`func_ovNNN_<addr>` name, or an anchor on the
  **declaration** (headers and sources under `arm9/include`, `arm9/src`): `void foo();  // 0x0201b0e4`.
- Ctors/dtors tag each ABI variant: `clFS(...);  // C2 0x0201a9e0`, `~clFS();  // D0 0x.. D1 0x.. D2 0x..`.
- Thunks anchor on the method they enter, tagged `Thn<N>` (`_ZThn<N>_`), `Tv0_n<K>` (`_ZTv0_n<K>_`, vcall at
  vptr-K) or `Tvn<N>_n<K>` (`_ZTvn<N>_n<K>_`): `virtual void f();  // 0x02025908 Thn12 0x02025ba4 Thn24 0x02025ccc`;
  on dtor lines prefix the code: `Tv0_n48_D1 0x02025c2c`. `K` depends on the virtual base's declaration order.
- Data: anchor a global-scope definition/extern: `TPData bufs[2];  // 0x0205bac4`; a multi-line
  initializer may carry it on its closing `};` line instead. Vtables/RTTI/VTTs (`_ZTV/I/S/T`) are
  manual (`map-cpp-tu`); a VTT nobody references is dead-stripped from the ROM (clDfxSh/Vr/Ex).
- Allocation operators anchor like functions; keyed by (class, name, arity, class-typed param names), never
  by the name-only fallback.
- Join key is (enclosing class, name) — overridden virtuals anchor per class. Name-only fallback applies only
  to free functions whose anchors agree.
- Module: the file's `// objdiff-target: …_dsd_gap@<mod>_N.o` picks whose `symbols.txt` is edited; misses fall
  back to main/itcm/dtcm. Overlays are never guessed — name them: `// ov122 0x0206d9b4`.
- `// +0xNN` is a struct offset (see `struct_offsets`), never an anchor.
- `// stripped` on a declaration = function absent from the ROM (dead-stripped); silences its `UNPLACED`.
- Reports: `UNPLACED` (semantic name, no address; or anchor nobody owns), `CONFLICT` (same key, different
  addresses), `ambiguous` (one address, two names), `duplicate anchor`, `NOANCHOR` (named in
  `symbols.txt` but its declaration lacks the anchor; prints the address to add). Both skip `sdk_name`s in
`config/sdk_mappings.json` — SDK inlines emitted out-of-line in a game TU, e.g. `backup.c`'s `CARD_*Async`. `--strict` exits 1 on
  UNPLACED/CONFLICT. `SDK-MAPPED` (counted as a conflict): an anchored game name at an address
  `sdk_mappings.json` owns -- not renamed; drop the JSON entry if it is really game code.

### apply_sdk_mappings.py
Renames `func_XXXX` → SDK name from `config/sdk_mappings.json` across every `config/**/symbols.txt` and
sources in `arm9/src`, `arm9/include`, `lib` (NitroSDK/mw-libraries excluded). Idempotent; prerequisite of
`make delinks`. Exit 1 on conflicting mappings. Only placeholder names (`func_`/`data_<addr>`) are
renamed; a real name at a mapped address is warned about and left alone (never rewrites game source).
`apply_sdk_mappings.py [--dry-run] [-v]`

### struct_offsets.py — `// +0xNN`
Checks/annotates trailing `// +0xNN` on named members in `arm9/include/main` and `arm9/src/main`.
`make offsets` (check, exit 1 if missing/stale), `make offsets-apply` (inside `diff`/`progress`); `OFFSET_ARGS`.
`struct_offsets.py [paths...] [--apply] [--all] [--no-cache] [--no-bitfields] [--keep-probes] [-v]`
- Offsets come from mwcc: a probe TU takes `&((T*)0)->m` with game flags; falls back to appending to a copy
  of an including TU, then per-member probes.
- `+0x` is reserved: `sync_renames` ignores an address preceded by `+`. Lines already carrying a `// 0xADDR`
  anchor are skipped.
- Bitfields: storage unit from DWARF (`-sym on`), cross-checked against the probe; disagreement ⇒ skip. Only
  the first line of a run is annotated.
- `field*`/`pad_*`/`unk_*` are skipped unless `--all` (currently crashes on `arm9/src/main/data/clMesWin.h`).
- Cache `build/offsets/cache.json`, keyed on content of header + local includes + fallback TU + this script +
  compiler + flags. Probes are deleted unless `-v`/`--keep-probes` or a probe failed.

### data_syms.py
Fixes dsd's data-symbol splits. **Config-only and dry-run unless `--apply`.**
- `place [--unit U ...]` (default: every non-`main/` unit): places a unit's `.o` data objects in main's
  `symbols.txt`. A section's ROM base comes from its uniquely-named placed objects, then iteratively from
  reloc pairs inside placed data (`.rela.data` vs `relocs.txt`); every object is then renamed (`data_x`),
  added (pool interior, no dsd symbol) or confirmed. Reports `SPLIT` (symbols inside an object → `merge`)
  and `CONFLICT` (anchors disagree — never guessed). `--apply` writes `symbols.txt` + `sdk_mappings.json`;
  then `rm -f build/delinks/.stamp && make progress`. Run after `sdk-propose --apply` until 0 changes.
  `@NNNN` (anonymous) objects are skipped; `name$NNNN` function statics are placed.
- `merge BASE ELEM... [--elem-size N] [--config-dir D]`: drop ELEM symbols, re-point relocs `to:<elem>` →
  `to:<base> add:<off>`. Refuses if ELEMs aren't after BASE, cross modules, or leave an unmerged symbol between.
- `merge-source BASE ELEM... --elem-size N [--addr-from F] [--src-root D] [--globals H]`: source side — size
  `BASE[N]` in `globals.h`, drop element externs, rewrite `&elem` → `&BASE[i]`. Regex-based; review the diff.
  Use `--addr-from` with the pre-merge `symbols.txt` if `merge --apply` already ran.
- `rebase NAME NEW_ADDR`: move a symbol down to its object start, adding the delta to each reloc's `add:`
  (e.g. vtable referenced only at `+8` ⇒ dsd placed it 8 late). Then `rm -f build/delinks/.stamp && make delinks`.

### static_names.py
Looks names up in the 3DS symbol exports (BIS DX = `DX`, Dream Team = `DT`) at `../static_names/`. Naming
evidence for close-tu only — 3DS addresses don't map to DS. Class keys drop `cl`/`in`/`ns` (ours) and `Ctr`
(3DS); types compare after `long`→`int`. Findings: `notes/static_names_parity.md`.
- `static_names.py clCellAnime` — every member of the namesake class(es), tagged DX/DT/DX+DT.
- `static_names.py <regex>` — classes matching it, else members whose name matches.
- `static_names.py --survey [-o F]` — every DS class with symbols: per method matches / params differ /
  not in 3DS / placeholder (+ same-arity 3DS candidates), unused 3DS members, classes with no namesake,
  free functions whose name is a 3DS member, and every 3DS free function (pair those by signature).
- `static_names.py --params <regex>` — 3DS functions whose parameter list matches (finds a twin under a
  different name, e.g. `--params 'short, GlobalEvent'` → `GetRegFlag`).

---

## Per-function matching

### fn_diff.py
Normalized instruction diff of one function: compiled `.o` vs delinked target.
`fn_diff.py <symbol> [--mine X.o] [--target X.o] [--target-symbol NAME] [--pool] [--context N] [--frame]`
- Exit 0 match / 1 diff / 2 error. Empty extractions are refused, so a match is never vacuous.
- Without `--mine` searches `build/arm9/src/**/*.o`, then `build/scratch/**/*.o`.
- Without `--target`: main gap, else the first ITCM/DTCM gap defining the symbol (prints `note: target is …`).
  A `func_<addr>` no object defines falls back to the mangled C++ method embedding it
  (`_ZN5clLfx13func_02027d30ElPt`), used on both sides when the target carries it (synced names).
- Branch targets become instruction deltas (`b <T+12>`), so a wrong-block jump is a diff; `bl`/`blx`/`bx`
  stay `<T>` (relocs).
- `--target-symbol` for a mangled name vs a still-`func_<addr>` target. `--pool` includes literal pools: words compare by value, relocs as `<R>`; reloc vs plain word resolves via the symbol address when known, else counts equal with a note (link symbols like `SDK_OVERLAY_*_ID`), as `obj_match` does.
- `--frame` prints the spill-slot table by first use: slot order is reverse first-assignment order; adjacent
  same-kind slots = one shared variable.

### grind.py
Batch-scores source variants of one function: each is spliced into a copy of the live TU under
`build/scratch/grind/` and compiled with the TU's real `make -n` line. Never writes game source.
`grind.py <symbol> [--tu P] [--func NAME] [--variants vars.py | --bodies GLOB... | --perm-decls "a;b;c"] [--show NAME|base] [--write NAME OUT] [--keep NAME] [--jobs N] [--top N] [--target-symbol S]`
- No variants = identity check of the live function. An undecompiled function is inserted after its
  `// arm_func_end` comment.
- `--variants` file is exec'd with `base`, `sub(text, old, new)` (asserts `old` exists),
  `perm_decls(text, "a;b;c")`, `re`, `itertools`, `ROOT`; must define `V = {name: function text}`.
- `--perm-decls`: the declarations must be adjacent lines with nothing after `;`.
- Columns: `raw` differing lines; `norm` same with registers/stack slots masked (`raw>0, norm==0` ⇒ pure
  rotation); `insn`; `R<i>=raw/norm` per region (target chunk ending at a backward branch, i.e. a loop);
  register swaps.
- Exit 0 if the best variant matches, 1 if not, 2 on a `--show` compile error. `--keep` leaves the spliced
  TU/`.o` (findable by `fn_diff`).
- `--dump DIR` writes every variant's unified diff to `DIR/<name>.diff`; `--require REGEX` (searched in the
  variant's asm, `(?s)` for multi-line) sorts variants lacking it last and prefixes them `!` — use it to hold
  a register-role signature fixed (e.g. `(?s)mov\tr9, r8.*add\tlr, lr, #4`) while optimising structure.
- `perm_variants.py` (importable from a variants file via `sys.path.insert(0, str(ROOT/"tools/scripts"))`):
  `Grid(template).axis(name, options).build(sample=N)` fills `$name` slots (`string.Template`) with the
  cartesian product of the axes; `perms([(key, text), ...], sep)` gives every order of a declaration or
  statement group as `{"keys": joined}`. Example grids: `build/scratch/dfx8/vars_eb0*.py`.

### rank_diff.py
Register-coloring rank diff for rotation residues: rebuilds webs/interference from the final asm and infers
mwcc's color-pop order.
`rank_diff.py <symbol> [--mine X.o] [--target X.o] [-v] [--brief]`, `rank_diff.py --validate [--limit N]`
- "RANK FLIPS" = pairs the target forces A-before-B but yours forces B-before-A; fix those, the rest cascades.
- `-v` adds target-only forced edges; `--brief` prints `<flips> <webs differing>`; `--validate` re-checks the
  model on matched functions. `objective()`/`flips()` are used by the patched permuter scorer.

### schedsim/ — instruction-scheduler model
Model of mwccarm's two scheduling passes. Exact on the compiler's own pcode: 9,270/9,270
blocks over all game TUs (2026-11-15). Windows only (drives `mwccarm.exe` under a debugger). Outputs in `build/schedsim/`.
- `parity.py [tu...] [--variant stock]` — full check: dumps every scheduled block, rebuilds the dependency graph,
  re-runs the pick, compares with the real graph and real order. No args = every `arm9/src` TU. Details of any
  failure in `build/schedsim/parity.log`. Re-run after a compiler change.
- `pcdump.py <tu> <out.jsonl> [--variant V] [--src copy.c]` — per-block pcode dump (pass 1 = virtual regs): operands,
  flags, alias records, real edges/heights, real output order. `--src` compiles a scratch copy of the TU.
- `show.py <dump.jsonl> [idx...] [--grep RE] [--picks] [--edges]` — list blocks; for chosen ones print textual ->
  scheduled position, latency, height, alias (`W` = worst case) and, with `--picks`, every pick with its candidates
  and the deciding level (urgency / release / height / descriptor / pressure cost).
- `p2sim.py <dump.jsonl> <pass-1 block idx> [vreg=physreg ...]` — replays pass 2 on a pass-1 block's output order with the
  given physical registers: answers "would this block look like the target if pass 2 had rescheduled it?" (palAnimRunOne).
- `ldmtrace.py <tu> [--src copy] [--func NAME] [--out F] [--near] [--deletes]` — traces the post-colouring ldr/str → ldm/stm
  merge (`notes/mwcc_scheduler.md` section 13): per visited `ldr`/`str`, the pair found (with the instructions
  between), the rejecting check (`store between`, `earlier load writes its own base register`, `dst used between`,
  offsets ...) or `MERGED -> ldmia ...`. Physical registers, post-colouring order. `--near` also prints pairs refused
  before the move checks (register order, indexed load not first, ...) and visits with no candidate. `--func` = name
  as mwcc holds it (methods unqualified). Object goes to `build/schedsim/obj/ldmtrace/`. Also reports redundant-load
  removal (section 13.7: candidate, `-> mov` or deleted, dst-redefined; `--near` adds base/store near-misses).
  `--deletes` lists every instruction deleted between pass 1 and pass 2, labelled: peephole handler address,
  colouring-loop coalesce, or assign's same-colour copy (13.8). A copy present in pass 1 and gone in the output shows
  here.
- `cc.py` — patched compiler copies (`nosched`, `p1off`, `p2off`), created on demand under `build/schedsim/cc/`.
- `pcsim.py` — the model (graph build, alias predicate, pick, pressure mode, ARM9 costs). `opinfo.json` = opcode names.
- `asmcheck.py <tu...> [--vin nosched --vout p1off] [--wslots 16,20]`, `asmsim.py`, `armparse.py` — approximate
  variant working from disassembly only (no alias info, ~97%); kept for quick A/B of two compiler variants.

Register colouring (`notes/mwcc_coloring.md`). Exact on 877/877 rounds over all game TUs (2026-11-18). Outputs in
`build/schedsim/col/`.
- `colparity.py [tu...]` — dumps every TU from a scratch copy; checks graph rebuild, costs, push order + stall picks,
  colours, post-rewrite registers, debugger object == normal object. No args = every `arm9/src` TU; uncompilable
  copies are SKIPs. Exit 1 on any mismatch; details in `build/schedsim/colparity.log`.
- `coldump.py <tu> <out.jsonl> [--src copy.cpp] [--func NAME] [--obj X.o]` — one line per function × round (0-based):
  graph, variables, merges, pcode + live-outs, costs, pushes (sweep/stall, degree), stall tables, colours. Without
  `--src` copies the TU to `build/schedsim/col/src/` first. `--func` = name as mwcc holds it (methods unqualified, ctors `!!C1`).
  - `--prera` also writes a `kind: "build"` record (whole-function pcode) at every graph build, including the pre-RA
    coalescing builds (caller `0x50b8a4`): ISel order with the argument `iCOPY`s before they merge.
  - `--force vN=rK ...` (needs `--func`) overwrites colours after assign, before the rewrite: the object shows what
    the peephole/ldm-stm merges and pass 2 make of that colouring (`--obj` to keep it).
- `colorder.py <dump> --func NAME [--edge A B] [--block ID --order SPEC [--show]]` — `--edge`: which instruction
  creates the interference (or, if absent, every def/use of both, so you can see which order would create it).
  `--order` reorders one block (`16:before:15;1:after:4`, or a full index list) and rebuilds liveness, edges and
  degrees from the pcode, then re-runs simplify + assign: edges gained/lost and webs that change register.
- `colshow.py <dump> [--func NAME] [--fn N] [--round N]` — no `--func`: list functions. Default: pop order by
  sweep/stall with registers, variables, defining insn, callee-reg acquisitions. Last round unless `--round`.
  - `--stalls` candidate tables (cost = 2R+D−M, current degree, value, pick); `--node vN...`; `--cost vN...` the
    reload groups / kill points / defs / copies behind a cost; `--why vA vB` pop-order reason + exact cost
    thresholds (re-simulated) + first-order degree gaps.
  - `--what-if "cost vN=K" "cost vN+=K" "edge -vA,vB" "edge +vA,vB"` re-runs simplify + assign, prints webs that
    change register. Coalescing is not modelled.
- `colsim.py` — the model (graph build, cost pass, simplify, assign, edits, parity check), importable.

### asm_smell.py
Hand-asm vs compiled-C classifier — run before any decomp.
`asm_smell.py <symbol>... [--target X.o]`, `asm_smell.py --sweep` (run by `make progress`/`diff`)
- Exit 0 C-like / 1 ASM / 2 error; `--sweep` always 0.
- Hard tells (any ⇒ asm): H1 `lr` popped then `bx lr` (except `push {r0-r3}` + `add sp` before `bx` = C with
  an address-taken reg param); H2 push after the prologue; H3 conditional `ldm`/`stm`; H4 conditional insn
  before any flag-setter; H5 `swp`/`mrs`/`msr`/`mcr`/`mrc`; H6 `add pc,pc` into rows that are neither `b` nor an inline return (`pop {..pc}`/`bx lr`).
- C tells reported: `pop_pc`, `pad_push` (`push {r3,…}`), `switch_table`.
- In SDK/vendor regions a hard tell may be vendor-built C with an older frame (FS_OpenFileFast) → SDK pipeline.
- `--sweep` covers compiled-but-unmatched functions, skips `asm`-defined ones, and warns when `main_7_todo.md` is older than the newest `.o`. Duplicate names: first instance only.

### ../permuter/extract_target_asm.py
Writes one function from a delinked `.o` as assembleable `.s` (`glabel`, `.L` labels, pool `.word`s via
reloc symbols) for decomp-permuter's `import.py`.
`extract_target_asm.py <delink.o> <func> [-o out.s]`

---

## SDK identification

### sdk_propose.py
The one SDK-identity tool. Proposes a name for every unassigned function that `obj_match`-compares 100%
against a function in `build/lib` or a prebuilt archive member (`ARCHIVES`, extracted to `build/prebuilt/`).
Picks among identical candidates by, in order: `called` (an already-matched caller's reloc names it),
`adjacent` (candidate's object owns the neighbouring mapped function, in object order), `unique`.
Also proposes `data_x` -> SDK global from the pools of matched functions (addend 0, 1:1 only).
`sdk_propose.py [--gap main_7|itcm_1|dtcm_1] [--lo 0xADDR] [-v] [--apply]` (`make sdk-propose`).
- `-v` lists unresolved functions with their candidates and skipped data.
- `--apply` appends mappings + objdiff units to `config/sdk_mappings.json`; then `make progress`, and
  re-run until nothing new. Resident modules only: mappings are keyed by address, overlays share addresses.
- Needs `make sdk`. A 100% proposal can still be wrong for byte-identical siblings with no caller and no
  neighbour; those are left unresolved, not guessed.

### sdk_compile_audit.py
Which SDK/MSL/syscall `.c` files fail to compile (sp1p2, incl. `SDK_SKIP`) — those have no `.o`, so
`sdk_propose` can't see them. `make sdk-audit`. ~2 min.
`sdk_compile_audit.py [--reasons] [--list-fail] [--stub H] [--inc DIR]`

---

## TU scouting

### tu_cluster.py
Candidate TUs for one module by narrowly-shared data (file-local statics). Data with more than
`--max-shared` referrers or spread wider than `--max-span` counts as global. Modules never mix.
`tu_cluster.py [--module main|ovNNN] [--calls] [--min-shared 2] [--max-shared 6] [--max-span 0x4000] [--min-cluster 2] [--only-open] [--report R]`
- `--report` (default `build/report.json`, usually absent — pass an `obj_match.py --out` file) adds `[x]`/`[~]`.
- Flags matched members living in separate files.

---

## ROM data

### uncomp.py
Decodes the game's LZ+RLE stream format (ITCM `uncomp.c`: varint `[totalSize][recordCount-1]`, then records
with a 2-byte prefix; 2-bit ops end/literal/copy (12-bit distance, len `(b1&0xf)+2`)/fill). Verified exact on
every `FMapData.dat` map chunk. Importable (`decode(data, offset) -> (bytes, end)`).
`uncomp.py FILE OFFSET [-o OUT]`
