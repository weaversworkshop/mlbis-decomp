// objdiff-target: build/delinks/_dsd_gap@ov004_5.o

#include "globals.h"

#include "ov004/clFieldEnemy.h"
#include "ov004/clFieldRock.h"
#include "ov004/clFieldBoard.h"

#include "main/clGameMain.h"
#include "main/sndEmitter.h"

#include "ov004/clFDfx.h"
#include "ov004/clField.h"
#include "ov004/clFieldSystem.h"

extern "C" {

#include <nitro.h>

#include "main/playerStatus.h"

#include "ov003/fieldMath.h"

// --- Extern Data Variables --- //


// --- Extern Functions --- //

// --- Variable Definitions --- //

const s16 popupSeDelaysB[3] = { 4, 8, 8 };  // 0x0210c01c
const FieldChrSpawn rockSpawn = { 0, 0, 0, 0, { 1, 0, 0 }, 0xffff, -1, 0xffff, { 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 7, 0 } };  // 0x0210c040
const s16 popupSeDelaysA[3] = { 4, 8, 8 };  // 0x0210c022
const s32 popupSeIdsA[3] = { 0x2002000f, 0x20020024, 0x20020010 };  // 0x0210c028
const s32 popupSeIdsB[3] = { 0x2002000f, 0x20020024, 0x20020010 };  // 0x0210c034
const s32 rockBreakSe[6] = { 0x2000b, 0, 0x20048, 0, 0x2000b, 0 };  // 0x0210c054
const s8 stunFlickerDurations[32] = {  // 0x0210c06c
    -1,
    6, 10, 6, 10, 6, 8, 6, 8, 6, 8, 6, 8,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    4, 4, 4, 4, 4, 4, 4, 4,
    -1,
};
const s8 data_ov004_0210c08c[70] = {  // 0x0210c08c
    -1,
    4, 8, 4, 8, 4, 6, 4, 6, 4, 6, 4, 6,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    -1,
};

// --- Function Declarations --- //

}

// --- Function Definitions --- //

// MATCHED 100%
clFieldEnemy::clFieldEnemy(clFieldBase * field, u8 id, FieldChrSpawn * spawn, u32 param4) : clFieldChr(field, id, spawn, param4) {
    this->field3c4 = 0;
    this->field3c4_6 = 1;

    this->field245_4 = 0;

    this->field2a8_24 = 0;
    this->field2a8_26 = 1;
    this->field2a8_27 = 0;
    this->field2a8_28 = 0;

    this->defeatFlagId = (spawn != NULL) ? spawn->field0e : 0xffff;

    this->field2a8_0 = 0;
    this->field2a8_5 = 0;

    this->defaultCollisionFlags = this->collisionFlags;
}

// MATCHED 100%
clFieldEnemy::~clFieldEnemy() {}

// MATCHED 100%
void clFieldEnemy::update() {
    this->clFieldChr::update();

    if (this->stunTimer != 0) {
        if (--this->stunTimer == 0) {
            this->recover();
        }
    }
}

// MATCHED 100%
void clFieldEnemy::postUpdate() {
    if (this->active) {
        switch (this->state) {
            case 0: {
                switch (this->step) {
                    case 0: {
                        if (!this->getScreen() && this->hopShakeState != 1 && this->altitude == 0 && !this->offScreen) {
                            UnkStruct_F6C * ctrls = data_ov004_0210fda8->field6c;
                            clFieldChr * ctrlChr = ctrls->field00[ctrls->field10_1]->func_ov004_020876f8();
                            if (ctrlChr->field22c == 25) {
                                this->startHopShake();
                            }
                        }
                        break;
                    }
                    case 2: {
                        clField * field = (clField *)this->field;
                        if (field->brightness > FX32_CONST(-16) && field->brightness < FX32_CONST(16) && !field->fadeActive) {
                            if (this->getScreen()) {
                                clFDfx * fx = field->unk_virtual_19(0x49);
                                fx->func_ov006_021237ac(this, 0, 0, 0);
                                fx->func_ov006_02123704(0, 0, 0);
                            } else {
                                clFDfx * fx = field->unk_virtual_19(this->field3c4_9 ? 0xba : 0xbb);
                                fx->func_ov006_021237ac(this, 0, 0, 0);
                                fx->func_ov006_02123704(0, 0, 0);
                            }

                            sndEmitPlayTracked(0x20182, &this->screenX, &this->screenY, 0, 0, 0, this->getScreen(), 0);

                            this->active = 0;
                            this->setVisible(0);
                        }
                    }
                }
                break;
            }
            case 2: {
                switch (this->step) {
                    case 0: {
                        if (this->move.axes == 0) {
                            this->endJump();

                            this->flickerTimer = 4;
                            this->field310_4 = 0;
                            this->step++;
                        }
                        break;
                    }
                    case 1: {
                        if (--this->flickerTimer == 0) {
                            this->step++;
                        }
                        break;
                    }
                    case 2: {
                        u32 coins = this->getCoinNum();
                        UnkStruct_FF8 * coinRes;
                        switch (coins) {
                            case 1:
                                coinRes = &data_ov004_0210fda8->field124[1];
                                break;
                            case 5:
                                coinRes = &data_ov004_0210fda8->field124[2];
                                break;
                            case 10:
                                coinRes = &data_ov004_0210fda8->field124[3];
                                break;
                            case 50:
                                coinRes = &data_ov004_0210fda8->field124[4];
                                break;
                            case 100:
                                coinRes = &data_ov004_0210fda8->field124[5];
                                break;
                            default:
                                coinRes = NULL;
                                break;
                        }

                        this->changeCellAnime(coinRes, &data_ov004_0210fda8->field1030[1], 0, TRUE, this->getDefaultAnimeSpeed());

                        clFieldCellAnime * anime = this->cellAnime;
                        anime->endMode = 0;
                        anime->playCount = 1;
                        anime->ended = 0;

                        u8 percent;
                        if (findGearEffect(2, 0x35, &percent, NULL)) {
                            u32 bonus = coins * percent / 100;
                            if (bonus == 0) {
                                bonus = 1;
                            }
                            coins += bonus;
                        }
                        addCoins(coins);

                        this->startJump(FX32_CONST(4.2), FX32_CONST(0.6), 0);

                        sndEmitPlayTracked(0x2000f, &this->screenX, &this->screenY, 4, 0, 0, this->getScreen(), 0);

                        this->field310_4 = 1;

                        clFDfx * fx = ((clField *)this->field)->unk_virtual_19(0x3f);
                        fx->func_ov006_021237ac(this, 0, 0, 0);
                        fx->func_ov006_02123704(0, 0, 0);

                        this->shadowSize = 0;
                        this->flickerTimer = 11;
                        this->step++;
                        break;
                    }
                    case 3: {
                        if (--this->flickerTimer == 0) {
                            this->endJump();

                            this->flickerTimer = 28;
                            this->step++;
                        }
                        break;
                    }
                    case 4: {
                        if (--this->flickerTimer == 0) {
                            this->changeCellAnime(&data_ov004_0210fda8->field124[0], &data_ov004_0210fda8->field1030[1], -1, TRUE, 0);

                            clFieldCellAnime * anime = this->cellAnime;
                            anime->endMode = 0;
                            anime->playCount = 1;
                            anime->ended = 0;

                            this->cellAnime->setPaused(0);
                            this->step++;
                        }
                        break;
                    }
                    case 5: {
                        if (this->cellAnime->paused) {
                            this->active = 0;
                            this->setVisible(0);
                            this->step = 0;
                        }
                    }
                }
            }
            case 1:
            default:
                break;
        }

        this->clFieldChr::postUpdate();
    }
}

// MATCHED 100%
void clFieldEnemy::stun() {
    this->flicker((s8 *)stunFlickerDurations, 32);

    this->active = 0;
    this->pause();

    this->stunTimer = 180;
}

// MATCHED 100%
void clFieldEnemy::recover() {
    this->active = 1;
    this->resume();
}

// MATCHED 100%
void clFieldEnemy::remove(BOOL withEffect) {
    this->active = 0;
    this->endHopShake();
    this->cancelActions();

    if (this->visible) {
        if (withEffect) {
            this->active = 1;
            this->field2a8 = 0;
            this->step = 2;
            this->animeMode = 0;
            this->cellAnime->setPaused(1);
        } else {
            this->active = 0;
            this->setVisible(0);
        }
    }
}

// MATCHED 100%
void clFieldEnemy::func_ov004_020aa27c() {
    this->active = 0;

    if (this->visible) {
        this->flicker((s8 *)data_ov004_0210c08c, 70);

        this->field245_4 = 1;
        this->pause();
    } else {
        this->endHopShake();
        this->cancelActions();
    }
}

// MATCHED 100%
void clFieldEnemy::func_ov004_020aa330() {
    this->pause();

    this->hopShakeTimer = 60;
    this->hopShakeState = 3;
}

// MATCHED 100%
void clFieldEnemy::knockOut(clFieldChr * attacker) {
    this->endHopShake();

    if (this->field10.fieldac_1) {
        this->pause();
        this->field10.fieldac_3 = 1;
    }

    this->pauseAutoMove();

    clFDfx * fx = ((clField *)this->field)->unk_virtual_19(0x3b);
    fx->func_ov006_021237ac(this, 0, 0, 0);
    fx->func_ov006_02123704(0, 0, 0);

    this->field2a8 = 0;

    if (this->defeatFlagId != 0xffff) {
        BITSET_SET(gameWork.field0e4, this->defeatFlagId & 0xfff);
    }

    u16 angle = FX_Atan2Idx(this->posY - attacker->posY, this->posX - attacker->posX) + 0x4000;
    s32 dir = ((angle + 0x1000) / 0x2000) & 7;
    switch ((dir | 1) & 7) {
        case 1: {
            this->startMove(1, FX32_CONST(38), FX32_CONST(-26), 0, FX32_CONST(4), 0, FX32_CONST(4), 0, 1, 0, 1, 1, &this->move);
            break;
        }
        case 3: {
            this->startMove(1, FX32_CONST(38), FX32_CONST(26), 0, FX32_CONST(4), 0, FX32_CONST(4), 0, 1, 0, 1, 1, &this->move);
            break;
        }
        case 5: {
            this->startMove(1, FX32_CONST(-38), FX32_CONST(26), 0, FX32_CONST(4), 0, FX32_CONST(4), 0, 1, 0, 1, 1, &this->move);
            break;
        }
        case 7: {
            this->startMove(1, FX32_CONST(-38), FX32_CONST(-26), 0, FX32_CONST(4), 0, FX32_CONST(4), 0, 1, 0, 1, 1, &this->move);
        }
    }

    this->startJump(FX32_CONST(3), FX32_CONST(0.3164), 0);

    sndEmitPlayTracked(0x20086, &this->screenX, &this->screenY, 0, 0, 0, this->getScreen(), 0);

    if (this->shadowSize == 0) {
        this->shadowSize = 1;
    }

    this->animeMode = 3;

    this->hasShadow = (this->screen) ? 0 : 1;

    this->state = 2;
    this->step = 0;
    this->hopShakeState = 0;

    this->drawOfsX = 0;
}

// MATCHED 100%
void clFieldEnemy::defeat() {
    this->endHopShake();

    if (this->field10.fieldac_1) {
        this->pause();
        this->field10.fieldac_3 = 1;
    }

    this->pauseAutoMove();

    this->animeMode = 3;

    this->hasShadow = (this->getScreen() == 0);
    this->shadowSize = 1;

    this->field2a8 = 0;

    if (this->defeatFlagId != 0xffff) {
        BITSET_SET(gameWork.field0e4, this->defeatFlagId & 0xfff);
    }

    this->state = 2;
    this->step = 2;
}

// MATCHED 100%
u32 clFieldEnemy::getCoinNum() {
    switch (this->field314b) {
        case 0x1000:
            return 5;
        case 0x100d:
            return 1;
        case 0x100e:
            return 1;
        case 0x100f:
            return 5;
        case 0x1010:
            return 5;
        case 0x1011:
            return 5;
        case 0x1012:
            return 5;
        case 0x1014:
            return 5;
        case 0x1019:
            return 5;
        case 0x101a:
            return 5;
        case 0x1023:
            return 5;
        case 0x1026:
            return 5;
        case 0x102a:
            return 5;
        case 0x102e:
            return 5;
        case 0x102f:
            return 5;
        case 0x1031:
            return 5;
        case 0x1034:
            return 10;
        case 0x1037:
            return 10;
        case 0x1043:
            return 10;
        case 0x1049:
            return 10;
        case 0x104a:
            return 10;
        case 0x104b:
            return 10;
        case 0x104c:
            return 10;
        case 0x104d:
            return 10;
        case 0x104e:
            return 10;
        case 0x104f:
            return 10;
        case 0x1050:
            return 10;
        case 0x1056:
            return 50;
        case 0x1057:
            return 50;
        case 0x1058:
            return 50;
        case 0x1063:
            return 50;
        case 0x1069:
            return 50;
        case 0x106e:
            return 100;
        case 0x106f:
            return 100;
        case 0x1070:
            return 100;
        case 0x1073:
            return 100;
        case 0x1081:
            return 100;
        case 0x3005:
            return 1;
        case 0x3007:
            return 1;
        case 0x3008:
            return 1;
        case 0x300a:
            return 1;
        case 0x300b:
            return 1;
        case 0x300c:
            return 1;
        case 0x300d:
            return 1;
        case 0x300e:
            return 1;
        case 0x300f:
            return 1;
        case 0x3010:
            return 1;
        case 0x3011:
            return 1;
        case 0x1090:
            return 1;
        case 0x1092:
            return 1;
        case 0x1093:
            return 1;
        case 0x1094:
            return 1;
        case 0x1095:
            return 1;
        case 0x1096:
            return 1;
        case 0x1098:
            return 1;
        case 0x1099:
            return 1;
        case 0x109a:
            return 1;
        case 0x109b:
            return 1;
        case 0x109c:
            return 1;
    }

    return 0;
}

// MATCHED 100%
void clFieldEnemy::updateFlicker() {
    if (this->flickerMode != 0) {
        this->clFieldChrPrim::updateFlicker();

        if (this->flickerMode == 0) {
            switch (this->field245_4) {
                case 1: {
                    this->resume();
                    break;
                }
                case 0:
                case 2:
                    break;
            }
            this->field245_4 = 0;
        }
    }
}

// MATCHED 100%
clFieldRock::clFieldRock(clFieldBase * field, u8 id, FieldChrSpawn * spawn, u32 param4) : clFieldChr(field, id, spawn, param4) {
    this->info = NULL;

    this->field3cc = 0;
    this->breakFx = 1;
}

// MATCHED 100%
clFieldRock::clFieldRock(clFieldBase * field, u8 id, UnkStruct_020aae54 * info) : clFieldChr(field, id, (FieldChrSpawn *)&rockSpawn, 1) {
    this->prevX = this->posX = info->x << FX32_SHIFT;
    this->prevY = this->posY = info->y << FX32_SHIFT;
    this->prevZ = this->posZ = info->z << FX32_SHIFT;

    this->itemPopup.state = 0;

    this->info = (info->field02 != 0 && getRegFlag(info->field04 + 0xe000, NULL, NULL) == 0) ? info : NULL;

    this->animeMode = 1;

    this->field3cc = 0;
    this->field3ce_3 = 1;

    switch (info->field00_1) {
        case 4: {
            this->func_ov004_020ab4f0(0x44);
            break;
        }
        case 7: {
            this->func_ov004_020ab4f0(0x22a);
            break;
        }
        case 5: {
            this->breakFx = 70;

            this->field2a8_25 = 0;

            this->kind = 1;

            this->field2a8_24 = 0;
            this->field2a8_26 = 0;
        }
    }

    this->field2a8_27 = 0;
    this->field2a8_28 = 0;
}

// MATCHED 100%
clFieldRock::~clFieldRock() {}

// MATCHED 100%
void clFieldRock::update() {
    switch (this->breakStep) {
        case 1: {
            if (this->field3ce_3) {
                clFDfx * fx = ((clField *)this->field)->unk_virtual_19(this->breakFx);
                fx->func_ov006_021237ac(this, 0, 0, 0);
                fx->func_ov006_02123704(0, 0, 0);

                this->active = 0;
                this->setVisible(0);

                if (this->info != NULL) {
                    this->itemPopup.start(this->field, this->info, this->posX, this->posY - this->posZ - FX32_CONST(32));
                }

                this->breakStep = 0;
            } else {
                this->cellAnime->func_ov003_0206a720(this->breakFx, -1);

                clFieldCellAnime * anime = this->cellAnime;
                anime->endMode = 0;
                anime->playCount = 1;
                anime->ended = 0;

                this->breakStep++;
            }

            sndEmitPlayTracked(rockBreakSe[this->kind * 2], &this->screenX, &this->screenY, rockBreakSe[this->kind * 2 + 1], 0, 0, this->getScreen(), 0);
            break;
        }
        case 2: {
            if (this->cellAnime->paused) {
                this->breakStep++;
            }
            break;
        }
        case 3: {
            this->active = 0;
            this->setVisible(0);

            this->breakStep = 0;
        }
    }

    this->clFieldChr::update();
}

// MATCHED 100%
void clFieldRock::postUpdate() {
    if (this->info != NULL) {
        this->itemPopup.update(this->field);
    }

    if (this->active) {
        if (this->breakStep == 0 && this->field3b8 != NULL) {
            switch (this->kind) {
                case 0: {
                    if (this->field3b8->getChrType() == 8) {
                        switch (this->field3b8->field22c) {
                            case 2:
                            case 0x2e:
                            case 0x2f:
                                this->breakStep = 1;
                                this->collisionFlags = 0;
                                break;
                            case 0x2d:
                                break;
                        }
                    } else if (this->field3b8->getChrType() == 1) {
                        if (this->field3b8->field22c == 0x1f || this->field3b8->field22c == 0x27) {
                            this->breakStep = 1;
                            this->collisionFlags = 0;
                        }
                    }
                    break;
                }
                case 1: {
                    if (this->field3b8->getChrType() == 8) {
                        switch (this->field3b8->field22c) {
                            case 0x2d:
                                this->breakStep = 1;
                                this->collisionFlags = 0;
                                break;
                            case 2:
                            case 0x2e:
                            case 0x2f:
                                break;
                        }
                    }

                    if (this->field3b8 != NULL && this->field3b8 != this->field3bc && !this->getScreen()) {
                        clFDfx * fx = ((clField *)this->field)->unk_virtual_19(0x10b);
                        fx->field14 = this->cellAnime;
                        if (fx->field14 != NULL) {
                            fx->field14->identity = 1;
                        }
                    }
                    break;
                }
                case 2: {
                    if (this->field3b8->getChrType() == 8) {
                        switch (this->field3b8->field22c) {
                            case 2:
                            case 0x2e:
                            case 0x2f:
                                this->breakStep = 1;
                                this->collisionFlags = 0;
                                break;
                            case 0x2d:
                                break;
                        }
                    } else if (this->field3b8->getChrType() == 1) {
                        if (this->field3b8->field22c == 0x1f || this->field3b8->field22c == 0x27) {
                            this->breakStep = 1;
                            this->collisionFlags = 0;
                        }
                    }
                    break;
                }
            }
        }

        this->clFieldChr::postUpdate();
    }
}

// MATCHED 100%
void clFieldRock::saveCellAnime() {
    this->clFieldChrPrim::saveCellAnime();
    this->itemPopup.state = 0;
}

// MATCHED 100%
void clFieldRock::updateShadowHeight() {
    if (this->kind == 2) {
        this->shadowDist = FX32_CONST(0.5);
    } else {
        this->clFieldChr::updateShadowHeight();
    }
}

// MATCHED 100%
void clFieldRock::func_ov004_020ab4f0(u32 breakFx) {
    if (this->info != NULL) {
        this->chrTypeMask = 0x70071ff;

        this->field2a8_0 = 1;
        this->field2a8_5 = 0;
        this->field2a8_7 = this->field2a8_1 = 1;

        this->field2b0_24 = 15;

        this->breakFx = breakFx;

        this->kind = 2;

        this->field310_9 = 0;

        this->field2a8_24 = 1;
        this->field2a8_25 = 0;
        this->field2a8_26 = 1;

        this->hasShadow = 1;
        this->shadowSize = 5;
    } else {
        this->active = 0;
        this->setVisible(0);
    }
}

// MATCHED 100%
clFieldBoard::clFieldBoard(clFieldBase * field, u8 id, FieldChrSpawn * spawn, u32 param4) : clFieldChr(field, id, spawn, param4) {
    this->field3c0 = 0;
}

// MATCHED 100%
clFieldBoard::~clFieldBoard() {}

// MATCHED 100%
void clFieldBoard::update() {
    switch (this->kind) {
        case 1: {
            switch (this->moving) {
                case 0:
                    break;
                case 1: {
                    dir8ToVec(this->facing, FX32_CONST(1.7), &this->velX, &this->velZ);
                    this->velX &= FX32_CONST(-0.5);
                    this->velZ &= FX32_CONST(-0.5);
                }
            }
            break;
        }
        case 0:
        case 2:
        default:
            break;
    }

    this->clFieldChr::update();
}

// MATCHED 100%
void clFieldBoard::postUpdate() {
    switch (this->kind) {
        case 0:
            break;
        case 1: {
            clFieldCtrlChr * ctrl = data_ov004_0210fda8->field6c->field00[0];
            clFieldChr * lead = ctrl->field04;
            clFieldChr * follower = ctrl->field38;
            BOOL carrying = FALSE;

            if (lead->carrierId == this->id) {
                if (!follower->active || follower->carrierId == this->id) {
                    carrying = TRUE;
                }
            }

            switch (this->moving) {
                case 0:
                    break;
                case 1: {
                    if ((this->posX == this->prevX && this->posZ == this->prevZ) || (this->resolveOn && this->mapContact != 0) || !carrying) {
                        sndEmitStopId(0x2019f);
                        this->moving = 0;
                    } else if (lead->field2b0_4 || (follower->active && follower->field2b0_4)) {
                        this->posX = this->prevX;
                        this->posY = this->prevY;
                        this->posZ = this->prevZ;
                        this->altitude = this->prevAltitude;
                        sndEmitStopId(0x2019f);
                        this->moving = 0;

                        lead->posX = lead->prevX;
                        lead->posY = lead->prevY;
                        lead->posZ = lead->prevZ;
                        lead->altitude = lead->prevAltitude;
                        lead->moveWithCarrier();

                        if (follower->active) {
                            follower->posX = follower->prevX;
                            follower->posY = follower->prevY;
                            follower->posZ = follower->prevZ;
                            follower->altitude = follower->prevAltitude;
                            follower->moveWithCarrier();
                        }
                    }
                    break;
                }
            }

            if (((clField *)this->field)->field1600_0 == 1) {
                if (carrying && this->cellAnime->getAnim() != 4) {
                    sndEmitPlayTracked(0x20061, &this->screenX, &this->screenY, 0, 0, 0, this->getScreen(), 0);
                    this->playAnime(4, -1, 1, TRUE);
                } else if (!carrying && this->cellAnime->getAnim() != 2) {
                    this->playAnime(2, -1, 1, TRUE);
                }
            }
            break;
        }
        case 2:
            break;
    }

    this->clFieldChr::postUpdate();
}

// MATCHED 100%
void clFieldBoard::collideWithChrs(clFieldChr * first) {
    this->clFieldChr::collideWithChrs(first);

    switch (this->kind) {
        case 0:
            break;
        case 1: {
            if (this->field2b0_6 != 0) {
                if (this->field3b8 != NULL && this->velX != 0 && this->field3b8->getChrType() == 4 && ((clFieldBoard *)this->field3b8)->kind == 2) {
                    this->posX = this->prevX + this->velX;

                    if (this->velX > 0) {
                        if (this->field3b8->field2f8_16) {
                            this->stopAt(first, this->field3b8->posX + this->field3b8->chrBoxLeft - this->chrBoxRight);
                        } else {
                            this->field3b8->posX = this->posX + this->chrBoxRight - this->field3b8->chrBoxLeft;
                            ((clField *)this->field)->unk_virtual_21(this->field3b8);
                            this->field3b8->updateShadowHeight();

                            if (this->field3b8->field2f8_16) {
                                this->stopAt(first, this->field3b8->posX + this->field3b8->chrBoxLeft - this->chrBoxRight);
                            }
                        }
                    } else {
                        if (this->field3b8->field2f8_18) {
                            this->stopAt(first, this->field3b8->posX + this->field3b8->chrBoxRight - this->chrBoxLeft);
                        } else {
                            this->field3b8->posX = this->posX + this->chrBoxLeft - this->field3b8->chrBoxRight;
                            ((clField *)this->field)->unk_virtual_21(this->field3b8);
                            this->field3b8->updateShadowHeight();

                            if (this->field3b8->field2f8_18) {
                                this->stopAt(first, this->field3b8->posX + this->field3b8->chrBoxRight - this->chrBoxLeft);
                            }
                        }
                    }
                } else {
                    this->stopAt(first, this->prevX);
                }
            }
            break;
        }
        case 2:
            break;
    }
}

// MATCHED 100%
void clFieldBoard::collideWithMapSide() {
    this->clFieldChr::collideWithMapSide();

    switch (this->kind) {
        case 0:
            break;
        case 1: {
            if (this->resolveOn && this->mapContact != 0) {
                sndEmitStopId(0x2019f);
                this->moving = 0;
            }
        }
        case 2:
            break;
    }
}

// MATCHED 100%
void clFieldBoard::stopAt(clFieldChr * chr, fx32 x) {
    fx32 dx = this->posX - x;
    fx32 dz = this->posZ - this->prevZ;
    while (chr != NULL) {
        if (this->id == chr->carrierId && this->id == chr->prevCarrierId) {
            chr->posX -= dx;
            chr->posZ -= dz;
        }

        chr = (clFieldChr *)chr->field08;
    }

    this->posX = x;
    this->posZ = this->prevZ;

    sndEmitStopId(0x2019f);
    this->moving = 0;

}

// MATCHED 100%
BOOL ItemPopup::start(clFieldBase * fieldBase, UnkStruct_020aae54 * info, fx32 x, fx32 y) {
    u16 itemId;
    clField * field = (clField *)fieldBase;
    clFieldSysCellAnime * anime = (clFieldSysCellAnime *)field->getFreeCellAnime();
    this->anime = anime;
    anime->reset();

    UnkStruct_FF8 * iconRes = data_ov004_0210fda8->func_ov004_020cc21c(info->field02);
    anime->initAlloc(field->unk_virtual_05(), 1, field->unk_virtual_06(), field->unk_virtual_07(), iconRes->field04Res, iconRes->field08, data_ov004_0210fda8->field1030[1].field04Raw, NULL);
    anime->endMode = 0;
    anime->playCount = 1;
    anime->ended = 0;
    anime->setPaused(0);

    if (!anime->visible) {
        anime->loadedCell = -1;
    }
    anime->visible = 1;

    anime->ofsX = x + FX32_CONST(16) - ((field->map->work.scrollX & ~0xff) << 4);
    anime->ofsY = y + FX32_CONST(16) - ((field->map->work.scrollY & ~0xff) << 4);
    anime->fieldda_1 = 1;
    anime->fieldc0_6 = 3;

    const s32 * seIds;
    const s16 * seDelays;
    if (info->field00_1 == 0) {
        anime->scaleX = 0;
        anime->scaleY = 0;
        this->state = 1;
        this->riseSpeed = FX32_CONST(5.248);
        seIds = popupSeIdsA;
        seDelays = popupSeDelaysA;
    } else {
        anime->scaleX = 0;
        anime->scaleY = 0;
        this->state = 4;
        seIds = popupSeIdsB;
        seDelays = popupSeDelaysB;
    }
    this->timer = 0;

    s32 seIdx;
    s32 addedNum;
    BOOL added = data_ov004_0210fda8->func_ov004_020cc260(info->field02, info->field00_10, &addedNum, &seIdx);
    fx32 ofsX = anime->ofsX;
    fx32 ofsY = anime->ofsY;
    sndEmitPlay(seIds[seIdx], ofsX >> FX32_SHIFT, ofsY >> FX32_SHIFT, seDelays[seIdx], 0, 0, field->unk_virtual_04(), 0);

    if (addedNum >= 0) {
        if (added) {
            switch (info->field02) {
                case 0x2014:
                case 0x2015:
                case 0x2016:
                    field->func_ov004_02096980();
                    break;
            }
        }

        s32 num = added ? addedNum : 0;
        s32 screenY = anime->ofsY >> FX32_SHIFT;
        itemId = info->field02;
        u16 textIdx = *getNameIdPtr(itemId) + (num != 1) + (num == 0);
        field->func_ov004_0208b908(getMessageText((itemId - 0x1000) >> 12, textIdx), num, screenY > 0x80 ? 0x14 : 0x90);
    }

    if (!added) {
        return FALSE;
    }

    putRegFlag(info->field04 + 0xe000, 1, NULL, NULL);
    return TRUE;
}

// MATCHED 100%
void ItemPopup::update(clFieldBase * fieldBase) {
    clField * field = (clField *)fieldBase;

    switch (this->state) {
        case 0:
            break;
        case 1: {
            if (this->riseSpeed != 0) {
                this->anime->ofsY -= this->riseSpeed;
                this->riseSpeed -= FX32_CONST(1);
                if (this->riseSpeed < 0) {
                    this->riseSpeed = 0;
                }
            }

            if (this->timer < 8) {
                fx32 scale = this->timer * FX32_CONST(1) / 8;
                this->anime->scaleX = scale;
                this->anime->scaleY = scale;
            } else if (this->timer == 8) {
                this->anime->scaleX = FX32_CONST(1);
                this->anime->scaleY = FX32_CONST(1);
            }
            this->anime->mtxDirty = 1;

            if (++this->timer > 8 && this->riseSpeed == 0) {
                this->timer = 0;
                this->state = 2;
            }
            break;
        }
        case 2: {
            if (++this->timer > 0x1c) {
                clFieldSysCellAnime * anime = this->anime;
                anime->release();
                field->unk_virtual_06()->compact(2);
                clFieldSystem * sys = data_ov004_0210fda8;
                anime->initAlloc(field->unk_virtual_05(), 1, field->unk_virtual_06(), field->unk_virtual_07(), sys->field124[0].field04Res, sys->field124[0].field08, sys->field1030[1].field04Raw, NULL);
                anime->endMode = 0;
                anime->playCount = 1;
                anime->ended = 0;
                anime->setPaused(0);

                if (!anime->visible) {
                    anime->loadedCell = -1;
                }
                anime->visible = 1;
                this->state = 3;
            }
            break;
        }
        case 3: {
            clFieldSysCellAnime * anime = this->anime;

            if ((BOOL)(anime->prevEnded && anime->ended) != FALSE) {
                anime->visible = 0;
                this->anime->release();
                this->state = 0;
            }
            break;
        }
        case 4: {
            this->anime->ofsY -= FX32_CONST(2.5);

            if (this->timer < 8) {
                fx32 scale = this->timer * FX32_CONST(1) / 8;
                this->anime->scaleX = scale;
                this->anime->scaleY = scale;
            } else if (this->timer == 8) {
                this->anime->scaleX = FX32_CONST(1);
                this->anime->scaleY = FX32_CONST(1);
            }
            this->anime->mtxDirty = 1;

            if (++this->timer > 0x10 && this->timer >= 8) {
                this->timer = 0;
                this->state = 5;
            }
            break;
        }
        case 5: {
            if (++this->timer > 0x1c) {
                clFieldSysCellAnime * anime = this->anime;
                anime->release();
                field->unk_virtual_06()->compact(2);
                clFieldSystem * sys = data_ov004_0210fda8;
                anime->initAlloc(field->unk_virtual_05(), 1, field->unk_virtual_06(), field->unk_virtual_07(), sys->field124[0].field04Res, sys->field124[0].field08, sys->field1030[1].field04Raw, NULL);
                anime->endMode = 0;
                anime->playCount = 1;
                anime->ended = 0;
                anime->setPaused(0);
                this->state = 3;
            }
            break;
        }
    }
}
