// objdiff-target: build/delinks/_dsd_gap@ov004_5.o

#include "globals.h"

#include "ov004/clFieldBlock.h"

#include "main/clGameMain.h"
#include "main/playerStatus.h"
#include "main/sndEmitter.h"

#include "ov004/clField.h"
#include "ov004/clFieldSystem.h"

extern "C" {

#include <nitro.h>

#include "itcm/cpu_mem.h"

// --- Extern Data Variables --- //

extern const s8 bumpOfsY[17];  // 0x0210c9d8

// --- Variable Definitions --- //

const s8 floatOfsY[4] = { 0, -1, -2, -1 };  // 0x0210c9c0
const s16 blockPopupSeDelays[3] = { 6, 6, 6 };  // 0x0210c9c4
const s32 blockPopupSeIds[3] = { 0x2002000f, 0x20020024, 0x20020010 };  // 0x0210c9cc
const FieldChrSpawn blockSpawn = { 0, 0, 0, 0, { 1, 0, 0 }, 0xffff, -1, 0xffff, { 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 1, 0, 0, 3, 0, 6, 0 } };  // 0x0210c9ec
const s32 blockHitSe[5] = { 0, 0x20025, 0x20025, 0x20025, 0x20025 };  // 0x0210ca00

s32 popupBaseOfsY = FX32_CONST(-24);  // 0x0210ee04

}

// --- Function Definitions --- //

// MATCHED 100%
clFieldBlockBase::clFieldBlockBase(clFieldBase * field, u8 id, FieldChrSpawn * spawn, u32 param4) : clFieldChr(field, id, spawn, param4) {}

// MATCHED 100%
clFieldBlockBase::~clFieldBlockBase() {}

// MATCHED 100%
clFieldBlock::clFieldBlock(clFieldBase * field, u8 id, FieldChrSpawn * spawn, u32 param4) : clFieldBlockBase(field, id, spawn, param4) {
    cpu_fill32(&this->work, 0, sizeof(this->work));

    this->work.kind = 0;
    this->work.full = 1;
    this->work.bumping = 0;
    this->work.floating = (BOOL)(this->field->unk_virtual_04() == 0);
    this->work.field00_7 = 0;

    this->work.floatTimer = 0;
    this->work.bumpTimer = 0;

    this->chrTypeMask = 0x7007fff;

    this->field2b0_24 = 16;
}

// MATCHED 100%
clFieldBlock::clFieldBlock(clFieldBase * field, u8 id, TreasureInfo * info) : clFieldBlockBase(field, id, (FieldChrSpawn *)&blockSpawn, 1) {
    cpu_fill32(&this->work, 0, sizeof(this->work));

    u32 screen = this->field->unk_virtual_04();

    this->prevX = this->posX = info->x << FX32_SHIFT;
    this->prevY = this->posY = info->y << FX32_SHIFT;
    this->prevZ = this->posZ = info->z << FX32_SHIFT;

    this->field314b = info->flagId + 0xe000;

    this->work.kind = info->kind;
    this->work.full = (getRegFlag(this->field314b, NULL, NULL) == 0);
    this->work.bumping = 0;
    this->work.floating = (BOOL)(screen == 0 && this->work.kind != 4);
    this->work.field00_7 = 0;
    this->work.floatTimer = 0;
    this->work.bumpTimer = 0;
    this->work.hitsLeft = info->hitNum;
    this->work.amountIdx = info->amountIdx;
    this->work.timerOn = 0;
    this->work.timer = this->work.hitsLeft * 24;
    this->work.itemId = info->itemId;

    this->animeMode = 1;

    this->chrTypeMask = 0x70071ff;

    this->field2b0_24 = 16;
    if (screen == 1) {
        this->field2b0_30 = 1;
    }
}

// MATCHED 100%
clFieldBlock::~clFieldBlock() {}

// MATCHED 100%
void clFieldBlock::initCellAnime(UnkStruct_FF8 * charRes, UnkStruct_FFC * plttRes, u32 param3, s16 speed) {
    this->clFieldChr::initCellAnime(charRes, plttRes, param3, speed);

    this->cellAnime->setAnim((this->work.full != 0), -1);
}

// MATCHED 100%
void clFieldBlock::updateXform() {
    this->clFieldChr::updateXform();

    for (s32 i = 0; i < 6; i++) {
        if (this->work.popups[i].state != POPUP_NONE) {
            clFieldSysCellAnime * anime = this->work.popups[i].anime;
            s32 baseY = popupBaseOfsY;
            anime->ofsX = this->screenX << FX32_SHIFT;
            anime->ofsY = baseY + (this->screenY << FX32_SHIFT) + this->work.popups[i].ofsY;

            if (this->field->unk_virtual_04() != 0) {
                if (this->cellAnime->ofsZ_0 == 0) {
                    anime->ofsZ_0 = 63;
                    anime->ofsZ_6 = this->cellAnime->ofsZ_6 - 1;
                } else {
                    anime->ofsZ_0 = this->cellAnime->ofsZ_0 - 1;
                    anime->ofsZ_6 = this->cellAnime->ofsZ_6;
                }

                anime->ofsZ_28 = this->cellAnime->ofsZ_28;
            }

            anime->updateXform();
        }
    }
}

// MATCHED 100%
void clFieldBlock::update() {
    if (!this->fieldd3_2 && this->work.full) {
        if (this->work.timerOn && this->work.timer != 0) {
            this->work.timer--;
        }

        if (this->work.bumping) {
            if (this->work.kind == 4) {
                clFieldCellAnime * anime = this->cellAnime;
                s32 endTime;
                if (anime->res != NULL) {
                    s16 anim = anime->anim;
                    s32 n = anime->getNumFrames(anim) - 1;
                    YanaRes * res = anime->res;
                    endTime = ANIM_ENTRY(res, ANIM_REC(res, anim), n)->time;
                } else {
                    endTime = 0;
                }

                if (++this->work.bumpTimer >= endTime) {
                    this->work.bumping = 0;
                }
            } else {
                this->drawOfsY = bumpOfsY[this->work.bumpTimer];

                if (++this->work.bumpTimer >= 17) {
                    this->work.bumping = 0;
                }
            }

            if (!this->work.bumping && this->work.kind != 0) {
                if (this->work.field00_7) {
                    this->work.field00_7 = 0;
                } else if (this->work.emptyAfter && (this->work.hitsLeft == 0 || this->work.timer == 0)) {
                    this->setFull(0);
                } else if (this->work.kind == 4) {
                    this->cellAnime->setAnim(1, -1);

                    clFieldCellAnime * anime = this->cellAnime;
                    anime->endMode = 0;
                    anime->playCount = -1;
                    anime->ended = 0;
                }
            }
        } else if (this->work.floating) {
            this->drawOfsY = floatOfsY[this->work.floatTimer / 8];

            if (++this->work.floatTimer >= 32) {
                this->work.floatTimer = 0;
            }
        }
    }

    for (s32 i = 0; i < 6; i++) {
        if (this->work.popups[i].state != POPUP_NONE) {
            switch (this->work.popups[i].state) {
                case POPUP_START: {
                    clFieldSysCellAnime * anime = this->work.popups[i].anime;
                    if (!anime->visible) {
                        anime->loadedCell = -1;
                    }
                    anime->visible = 1;
                    anime->setPaused(0);
                    anime->setAnim(0, -1);
                    anime->endMode = 0;
                    anime->playCount = 1;
                    anime->ended = 0;
                    anime->mtx._00 = 0;
                    anime->mtx._11 = 0;
                    this->work.popups[i].ofsY = 0;
                    this->work.popups[i].state = POPUP_RISE_INIT;
                }
                case POPUP_RISE_INIT:
                    this->work.popups[i].timer = 0;
                    this->work.popups[i].duration = 32;
                    this->work.popups[i].speed = -0x2800;
                    this->work.popups[i].accel = 0x3800 / this->work.popups[i].duration;
                    this->work.popups[i].state++;
                    break;
                case POPUP_RISE:
                    if (this->work.popups[i].timer >= this->work.popups[i].duration) {
                        if (this->work.popups[i].added) {
                            this->work.popups[i].state = POPUP_HOLD_INIT;
                        } else {
                            this->work.popups[i].state = POPUP_FALL_INIT;
                        }
                    } else {
                        this->work.popups[i].ofsY += this->work.popups[i].speed + this->work.popups[i].timer * this->work.popups[i].accel;
                    }
                    break;
                case POPUP_HOLD_INIT:
                    this->work.popups[i].timer = 0;
                    this->work.popups[i].state++;
                case POPUP_HOLD:
                    this->work.popups[i].timer++;
                    if (this->work.popups[i].timer >= 0x1c) {
                        this->work.popups[i].state = POPUP_VANISH_INIT;
                    }
                    break;
                case POPUP_VANISH_INIT: {
                    clFieldSystem * sys = data_ov004_0210fda8;
                    clFieldSysCellAnime * anime = this->work.popups[i].anime;
                    clFieldBase * field = this->field;
                    UnkStruct_FF8 * charRes = &sys->field124[0];
                    UnkStruct_FFC * plttRes = &sys->field1030[1];
                    anime->release();
                    field->unk_virtual_06()->compact(2);
                    anime->initAlloc(field->unk_virtual_05(), 1, field->unk_virtual_06(), field->unk_virtual_07(), charRes->field04Res, charRes->field08, plttRes->field04Raw, plttRes->field08);
                    if (!anime->visible) {
                        anime->loadedCell = -1;
                    }
                    anime->visible = 1;
                    anime->setPaused(0);
                    anime->setAnim(0, -1);
                    anime->endMode = 0;
                    anime->playCount = 1;
                    anime->ended = 0;
                    anime->setAllBasePriority(1);

                    this->work.popups[i].state++;
                    break;
                }
                case POPUP_VANISH: {
                    clFieldSysCellAnime * anime = this->work.popups[i].anime;
                    if ((BOOL)(anime->prevEnded && anime->ended) != FALSE) {
                        this->freePopup(i);
                    }
                    break;
                }
                case POPUP_FALL_INIT:
                    this->work.popups[i].speed += this->work.popups[i].timer * this->work.popups[i].accel;
                    this->work.popups[i].timer = 0;
                    this->work.popups[i].duration /= 2;
                    this->work.popups[i].state++;
                case POPUP_FALL:
                    if (this->work.popups[i].timer >= this->work.popups[i].duration) {
                        this->freePopup(i);
                    } else {
                        this->work.popups[i].ofsY += this->work.popups[i].speed + this->work.popups[i].timer * this->work.popups[i].accel;
                    }
                    break;
            }

            if (this->work.popups[i].state >= POPUP_RISE_INIT && this->work.popups[i].state < POPUP_HOLD_INIT) {
                if (this->work.popups[i].timer < 8) {
                    clFieldSysCellAnime * anime = this->work.popups[i].anime;
                    if (this->work.popups[i].timer + 1 >= 8) {
                        anime->mtx._00 = FX32_ONE;
                        anime->mtx._11 = FX32_ONE;
                    } else {
                        anime->mtx._00 = this->work.popups[i].timer * FX32_ONE / 8;
                        anime->mtx._11 = this->work.popups[i].timer * FX32_ONE / 8;
                    }
                }
                this->work.popups[i].timer++;
            } else if (this->work.popups[i].state >= POPUP_FALL && this->work.popups[i].state < 0x50) {
                this->work.popups[i].timer++;
            }
        }
    }

    this->clFieldChr::update();
}

// MATCHED 100%
void clFieldBlock::postUpdate() {
    this->clFieldChr::postUpdate();
}

// MATCHED 100%
void clFieldBlock::hit(u8 startTimer, u8 emptyAfter) {
    sndEmitPlayTracked(blockHitSe[this->work.kind], &this->screenX, &this->screenY, 0, 0, 0, this->screen, 0);

    if (this->work.full && !this->work.bumping) {
        this->drawOfsY = 0;

        this->work.bumping = 1;
        this->work.bumpTimer = 0;

        if (this->work.field00_7) {
            clFieldCellAnime * anime = this->cellAnime;
            if (!anime->visible) {
                anime->loadedCell = -1;
            }
            anime->visible = 1;
        } else {
            this->work.timerOn = startTimer;
            this->work.emptyAfter = emptyAfter;

            if (this->work.kind != 0) {
                u8 idx = this->work.nextPopup;
                clField * field = (clField *)this->field;
                if (++this->work.nextPopup >= 6) {
                    this->work.nextPopup = 0;
                }

                if (this->work.popups[idx].anime != NULL) {
                    this->work.popups[idx].anime->release();
                } else {
                    this->work.popups[idx].anime = (clFieldSysCellAnime *)field->getFreeCellAnime();
                }

                UnkStruct_FF8 * iconRes = data_ov004_0210fda8->func_ov004_020cc21c(this->work.itemId);
                UnkStruct_FFC * plttRes = &data_ov004_0210fda8->field1030[1];
                this->work.popups[idx].anime->initAlloc(field->unk_virtual_05(), 1, field->unk_virtual_06(), field->unk_virtual_07(), iconRes->field04Res, iconRes->field08, plttRes->field04Raw, plttRes->field08);
                this->work.popups[idx].anime->setAllBasePriority(1);
                this->work.popups[idx].anime->fieldda_1 = 0;
                this->work.lastPopup = this->work.popups[idx].anime;

                s32 seIdx;
                s32 addedNum;
                u16 itemId;
                BOOL added = data_ov004_0210fda8->func_ov004_020cc260(this->work.itemId, this->work.amountIdx, &addedNum, &seIdx);
                sndEmitPlayTracked(blockPopupSeIds[seIdx], &this->screenX, &this->screenY, blockPopupSeDelays[seIdx], 0, 0, this->screen, 0);

                if (addedNum >= 0) {
                    s32 screenY = this->work.lastPopup->ofsY >> FX32_SHIFT;
                    s32 num = added ? addedNum : 0;
                    itemId = this->work.itemId;
                    clField * msgField = (clField *)this->field;
                    u16 textIdx = *getNameIdPtr(itemId) + (num != 1) + (num == 0);
                    msgField->func_ov004_0208b908(getMessageText((itemId - 0x1000) >> 12, textIdx), num, screenY > 0x80 ? 0x14 : 0x90);
                }

                if (added) {
                    if (--this->work.hitsLeft == 0) {
                        this->work.timer = 0;
                    }
                    putRegFlag(this->field314b, 1, NULL, NULL);
                } else {
                    this->work.timerOn = 0;
                }

                this->work.popups[idx].added = added;
                this->work.popups[idx].state = POPUP_START;

                if (this->work.kind == 4) {
                    this->cellAnime->setAnim(2, -1);
                }

                this->field246_0 = 0;
            }
        }
    }
}

// MATCHED 100%
void clFieldBlock::setFull(u16 full) {
    if (this->work.full != full) {
        this->work.full = full;

        s16 anim;
        if (this->work.full == 0) {
            anim = 0;

            this->drawOfsY = 0;

            this->work.floatTimer = 0;
            this->work.timerOn = 0;
            this->work.timer = 0;

            this->animeMode = 0;
        } else {
            anim = this->cellAnime->getAnim();
        }

        this->cellAnime->setAnim(anim, -1);

        if (this->work.kind != 0) {
            putRegFlag(this->field314b, (this->work.full == 0), NULL, NULL);
        }
    }
}

// MATCHED 100%
void clFieldBlock::setFloat(u16 on) {
    if (this->work.floating != on) {
        this->work.floating = on;

        if (!this->work.floating) {
            this->drawOfsY = 0;

            this->work.floatTimer = 0;
        }
    }
}

// MATCHED 100%
void clFieldBlock::freePopup(u32 idx) {
    this->work.popups[idx].anime->release();
    this->work.popups[idx].anime = NULL;

    this->work.popups[idx].state = POPUP_NONE;

    s32 i = 0;
    while (i < 6) {
        if (this->work.popups[i].state != POPUP_NONE) {
            break;
        }

        i++;
    }

    if (i >= 6) {
        this->work.lastPopup = NULL;
    }

    this->field246_0 = 1;
}

// MATCHED 100%
void clFieldBlock::saveCellAnime() {
    cpu_fill32(this->work.popups, 0, sizeof(this->work.popups));

    this->clFieldChrPrim::saveCellAnime();
}
