#ifndef OV003_CL_GUIDE_MAP_CHR_H
#define OV003_CL_GUIDE_MAP_CHR_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clFieldCellAnime.h"
#include "ov003/clFieldChrBase.h"

typedef struct {
    s16 field00;
    s16 field02;
    u32 field04;
    u32 field08;
    s16 field0c;
    u8 field0e;
    s8 field0f;
    struct {
        u8 field10_0 : 2;  // +0x10
        u8 field10_2 : 1;
        u8 field10_3 : 1;
        u8 field10_4 : 4;
    };
    struct {
        u8 field11_0 : 1;  // +0x11
        u8 : 5;
        u8 field11_6 : 1;
        u8 field11_7 : 1;
    };
    u16 field12;
    fx32 field14;
    fx32 field18;
    u32 field1c;
    u32 field20;
} UnkStruct_FD4;

typedef struct {
    s8 field00;
    s8 field01;
    u8 field02;
    u8 field03;
    u8 field04;
} UnkStruct_FF8_18;

typedef struct {
    u8 pad_00[0x2];
    u8 field02;
    u8 pad_03[0x3];
} UnkStruct_FF8_24;

typedef struct UnkStruct_FF8 {
    FieldAnimeRes * field00;
    union {
        UnkStruct_FF8 * field04;
        YanaRes * field04Res;
    };
    u32 * field08;
    u8 * field0c;
    u8 * field10;
    u8 * field14;
    UnkStruct_FF8_18 * field18;
    u8 * field1c;
    u8 * field20;
    UnkStruct_FF8_24 * field24;
    u32 field28;
    u8 field2c;
    struct {
        u8 field2d_0 : 1;  // +0x2d
        u8 : 2;
        u8 field2d_3 : 1;
        u8 : 4;
    };
    u8 pad_2e[0x2];
} UnkStruct_FF8;

typedef struct UnkStruct_FFC {
    u32 * field00;
    union {
        UnkStruct_FFC * field04;
        u32 * field04Raw;
    };
    u16 * field08;
    u32 field0c;
    struct {
        u8 field10_0 : 1;  // +0x10
        u8 : 7;
    };
    u8 pad_11[0x3];
} UnkStruct_FFC;

class clGuideMapChr : public clFieldChrBase {
public:
    union {
        clFieldCellAnime * fieldd4;
        UnkStruct_FD4 fieldd4b;
    };
    UnkStruct_FF8 * fieldf8;
    UnkStruct_FFC * fieldfc;
    fx32 posX;  // +0x100
    fx32 field104;
    fx32 posY;  // +0x108
    fx32 field10c;

    clGuideMapChr(clFieldBase *, u8, UnkStruct_0206b0f4 *, u32);  // C2 0x0206b838 C1 0x0206b898
    virtual ~clGuideMapChr();  // D1 0x0206b8f8 D0 0x0206b928 D2 0x0206b960
    virtual void func_ov007_02115bf4();  // ov007 0x02115bf4
    virtual void releaseCellAnime(void);  // 0x0206b990
    virtual void func_ov007_02115c74(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // ov007 0x02115c74
    virtual void func_ov007_02115d54();  // ov007 0x02115d54
    virtual void func_ov007_02115d88();  // ov007 0x02115d88
};

#endif

#endif
