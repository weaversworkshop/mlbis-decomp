// objdiff-target: build/delinks/_dsd_gap@ov004_5.o

#include "globals.h"

#include "ov004/clField.h"

#include "main/clGameMain.h"
#include "main/sndEmitter.h"
#include "main/sound.h"

#include "ov003/fieldRoomInfo.h"
#include "ov004/clFieldSystem.h"

extern "C" {

#include <nitro.h>

#include "itcm/cpu_mem.h"

// --- Variable Definitions --- //

const u8 facingPadKeys[4] = { 4, 1, 8, 2 };  // 0x0210bfb0

}

// --- Function Definitions --- //

// MATCHED 100%
void clField::changeRoom(s32 room, s16 x, s16 y, s16 z, s32 facing, s32 walkIn, s16 arg7, s32 bgm, s32 fade, s32 arg10, s16 arg11, s32 arg12) {
    if (this->field1480.field00_0) {
        return;
    }

    u32 r11 = data_ov004_0210fda8->field6c->field10_1;
    clFieldCtrlChr * r4 = data_ov004_0210fda8->field6c->field00[r11];

    if (r11 != 0) {
        if (data_ov003_02073600[room].field4_5 != 0) {
            BITSET_SET(gameWork.field0e4, data_ov003_02073600[room].field4_5 & 0xfff);
        }

        this->field1480.field0e = x;
        this->field1480.field10 = y;
        this->field1480.field12 = z;
        this->field1480.field00_6 = facing;
        this->field1480.field00_12b = 1;
        this->field1480.field00_13b = 0;

        if (r4->func_ov004_020876f8()->field3f0_0 != 8) {
            r4->unk_virtual7(15);
            r4->field0c_9 = 0;
            r4->field0c_1 = 0;
        } else if (facing == 6 || facing == 2) {
            this->field1480.field10 += 8;
        }
    } else {
        if (r4->field10_2) {
            if (fade != 0 && r4->field04->func_ov004_020b1a3c() != 0) {
                return;
            }

            r4->field38->room = room;
            this->field1480.field00_10 = 3;
        } else {
            this->field1480.field00_10 = 1 << r4->field10_9;
        }

        this->field1480.x = x;
        this->field1480.y = y;
        this->field1480.z = z;
        this->field1480.facing = facing;
    }

    data_ov004_0210fda8->field10c2++;
    this->field1480.field00_0 = 1;
    this->field1480.walkIn = walkIn;
    this->field1480.field00_2 = 0;

    this->field1480.room = r4->room = r4->func_ov004_020876f8()->room = room;
    this->field1480.field06 = arg7;
    this->field1480.bgm = bgm;
    this->field1480.fade = fade;

    if (this->field1480.fade == 1) {
        this->startFade(0x7f, -0x10, 0x10);
        walkIn = 1;
    }

    if (walkIn != 0) {
        r4->field0c_0 = 1;
        r4->field0c_11 = facingPadKeys[facing / 2];
    }

    if (!gameWork.field4cc_1) {
        switch (bgm) {
            case -3:
                bgm = data_ov003_02073600[room].bgm;
            default:
                if (bgm == data_ov004_0210fda8->field10c0 && sndGetSeqNos() == (bgm | ((bgm + 1) << 16))) {
                    break;
                }

                if (this->unk_virtual_04() != 0 && bgm == 0) {
                    break;
                }

                if (bgm != 0) {
                    this->field1480.bgm = -1;
                }
            case -1:
            case 0:
                sndStartFadeSlot(1, 16, 0);
                sndStartFadeSlot(1, 16, 1);
            case -2:
                break;
        }
    }

    if (this->unk_virtual_04() != 0) {
        clFieldSystem * sys = data_ov004_0210fda8;
        cpu_fill32(((clField *)sys->field34[0])->field10c0, 0, 0x200);
        cpu_fill32(((clField *)sys->field34[1])->field10c0, 0, 0x200);
        sndEmitStopSlot1();
    } else {
        clFieldSystem * sys = data_ov004_0210fda8;
        cpu_fill32(((clField *)sys->field34[0])->fielde20, 0, 0x2a0);
        cpu_fill32(((clField *)sys->field34[1])->fielde20, 0, 0x2a0);

        if (r11 == 0) {
            clFieldSystem * r7 = data_ov004_0210fda8;
            if ((BOOL)(r7->field6c->field10_0 != 0) == FALSE && arg10 != 0) {
                if (data_ov003_02073600[room].field0_2 != r7->field34[this->unk_virtual_04() == 0]->fieldc0) {
                    ChangeRoomState * r0b = &((clField *)r7->field34[1])->field1480;
                    r0b->field00_0 = 1;
                    r0b->walkIn = 0;
                    r0b->field00_2 = 0;
                    r0b->room = data_ov003_02073600[room].field0_2;
                    r0b->field06 = arg11;
                    r0b->bgm = -3;
                    r0b->field00_10 = 0;

                    if (data_ov003_02073600[room].field0_22 != 0) {
                        BITSET_SET(gameWork.field05c, data_ov003_02073600[room].field0_22);
                    }

                    r0b->fade = arg12;
                    if (r0b->fade == 1) {
                        data_ov004_0210fda8->field34[1]->startFade(0x7f, -0x10, 0x10);
                    }

                    clFieldSystem * r4b = data_ov004_0210fda8;
                    cpu_fill32(((clField *)r4b->field34[0])->field10c0, 0, 0x200);
                    cpu_fill32(((clField *)r4b->field34[1])->field10c0, 0, 0x200);
                    data_ov004_0210fda8->field10c2++;
                }
            }
        }

        sndEmitStopSlot0();
    }

    data_ov004_0210fda8->field6c->field00[1]->field10_1 = 1;
}

// MATCHED 100%
void clField::func_ov004_02095fdc() {
    clFieldCtrlChr ** r6 = data_ov004_0210fda8->field6c->field00;

    if ((*r6)->room == this->fieldc0) {
        (*r6)->func_ov004_020b6a1c();

        clFieldPC * r7 = (*r6)->field04;
        (*r6)->field0c_0 = 0;

        if ((*r6)->field10_0 && r7->room == this->fieldc0) {
            if (this->field1480.field00_10b) {
                r7->posX = r7->prevX = this->field1480.x << FX32_SHIFT;
                r7->posY = r7->prevY = this->field1480.y << FX32_SHIFT;
                r7->posZ = r7->prevZ = r7->field438 = this->field1480.z << FX32_SHIFT;
                r7->facing = r7->prevFacing = this->field1480.facing;
            }

            r7->active = 1;

            if (r7->field3f0_0 != 4) {
                r7->setVisible(1);
            } else {
                clFieldChr * r5 = r7->unk_virtual_01(0);
                r5->initCellAnime(&data_ov004_0210fda8->field6c4[40], r7->fieldfc, 0, r7->field43c);
                r5->cellAnime->setAllPriority(0x1010101);

                if (this->unk_virtual_04() == 0) {
                    r5->cellAnime->ofsZ = 0x48;
                }
            }
        }

        clFieldPC * r0b = (*r6)->field38;

        if ((*r6)->field10_1 && r0b->room == this->fieldc0 && !r0b->fieldd3_2) {
            if (this->field1480.field00_11b) {
                r0b->posX = r0b->prevX = this->field1480.x << FX32_SHIFT;
                r0b->posY = r0b->prevY = this->field1480.y << FX32_SHIFT;
                r0b->posZ = r0b->prevZ = r0b->field438 = this->field1480.z << FX32_SHIFT;
                r0b->facing = r0b->prevFacing = this->field1480.facing;
            }

            r0b->active = 1;
            r0b->setVisible(1);
        }

        if (this->unk_virtual_04() == 0) {
            clField * r5 = (clField *)data_ov004_0210fda8->field34[1];

            if (r5->fieldd0b == 4 && r5->field1591_5 && data_ov003_02073600[(*r6)->room].field0_2 == r5->fieldc0) {
                r5->func_ov004_02096c3c();

                clFieldChr * r1b = (clFieldChr *)r5->field20[r5->field1594];
                fx32 r3 = r1b->posX - r5->fielda0;
                fx32 r0c = r1b->posY - r5->fielda8;

                if (r3 < FX32_CONST(115) || r3 > FX32_CONST(141) || r0c < FX32_CONST(120) || r0c > FX32_CONST(136)) {
                    r5->func_ov004_020899c8(r1b, 0, 0, 0x20, 1, 1, &r5->field152c);
                    r5->field1596 = r5->field1594;
                    r5->field1591_5 = 0;
                }
            }
        }
    } else if (data_ov003_02073600[(*r6)->room].field0_2 == this->fieldc0) {
        clFieldCtrlMario * r0 = (clFieldCtrlMario *)*r6;
        clFieldPC * r7 = r0->field04;

        if (r0->field10_0 && data_ov003_02073600[r7->room].field0_2 == this->fieldc0) {
            r0->func_ov004_02088dd4()->playAnime(0, -1, 1, TRUE);
            ((clFieldCtrlMario *)*r6)->func_ov004_02088dd4()->setVisible(1);
        }

        r0 = (clFieldCtrlMario *)*r6;
        clFieldPC * r2 = r0->field38;

        if (r0->field10_1 && data_ov003_02073600[r2->room].field0_2 == this->fieldc0) {
            r0->func_ov004_02088ddc()->playAnime(1, -1, 1, TRUE);
            ((clFieldCtrlMario *)*r6)->func_ov004_02088ddc()->setVisible(1);
        }

        if (this->field1591_5) {
            this->func_ov004_02096c3c();

            r0 = (clFieldCtrlMario *)*r6;
            this->func_ov004_02089484(r0->field10_9 ? r0->func_ov004_02088ddc() : r0->func_ov004_02088dd4(), 0, 0);
        }

        return;
    } else {
        r6++;

        if ((*r6)->room == this->fieldc0) {
            clFieldPC * r5 = (*r6)->func_ov004_020876f8();

            if ((*r6)->field10_0 && r5->room == this->fieldc0) {
                (*r6)->field0c_0 = 0;

                if (this->field1480.field00_12b) {
                    if (!this->field1480.field00_13b) {
                        r5->posX = r5->prevX = this->field1480.field0e << FX32_SHIFT;
                        r5->posY = r5->prevY = this->field1480.field10 << FX32_SHIFT;
                        r5->posZ = r5->prevZ = this->field1480.field12 << FX32_SHIFT;
                        r5->facing = r5->prevFacing = this->field1480.field00_6;
                    }

                    if (r5->moveState == 0x5a) {
                        clFieldChr * r0 = r5->unk_virtual_01(0);
                        r0->posX = r0->prevX;
                        r0->posY = r0->prevY;
                        r0->posZ = r0->prevZ;
                        r0->altitude = r0->prevAltitude;
                        r0->field2f8 |= 0x1000200;
                        r5->altitude = -1;
                        r5->forceGround = 1;
                    }

                    r5->active = 1;
                    r5->setVisible(1);
                }
            }
        }
    }

    if ((*r6)->room != this->fieldc0) {
        return;
    }

    clFieldPC * r5 = (*r6)->func_ov004_020876f8();

    if (this->field1591_5) {
        this->field1594 = r5->id;
    }

    if (r5->field3f0_13) {
        if (r5->getChrType() == 1) {
            if (r5->field3f0_0 == 15) {
                r5->moveSpeed = FX32_CONST(1.3);
                r5->airborne = 0;
                r5->fell = 0;
            }
        } else if (r5->field3f0_0 == 15 || r5->field3f0_0 == 2) {
            r5->moveSpeed = FX32_ONE;
            r5->airborne = 0;
            r5->fell = 0;
        }
    }

    if (this->field1480.walkIn) {
        fx32 r7 = 0;
        fx32 r8 = 0;

        switch (r5->facing) {
            case 6:
                r7 = -(r5->moveSpeed * 16);
                break;
            case 2:
                r7 = r5->moveSpeed * 16;
                break;
            case 0:
                r8 = -(r5->moveSpeed * 16);
                break;
            case 4:
                r8 = r5->moveSpeed * 16;
                break;
        }

        r5->prevX = r5->posX -= r7;
        r5->prevY = r5->posY -= r8;
        r5->startMove(1, r7, r8, 0, 0, 0, 0, 0, 0, 0, 1, 1, &r5->field3f4);

        if (r5->field3f4.axes != 0) {
            r5->field3f4.paused = 1;
        }

        if (this->field1591_5) {
            this->func_ov004_02089484(r5, r7, r8);
            this->field1596 = this->field1594;
            this->field1591_5 = 0;
        }
    } else if (this->field1591_5) {
        this->func_ov004_02089484(r5, 0, 0);
    }

    if (r5->getChrType() != 0) {
        return;
    }

    clFieldCtrlChr * r0e = *r6;
    if (r0e->field10_5 == 0) {
        return;
    }

    if (this->field1480.field00_11b) {
        fx32 r2 = r5->posX;
        fx32 r3 = r5->posY;

        switch (r5->facing) {
            case 6:
                r2 += r0e->field998;
                break;
            case 2:
                r2 -= r0e->field998;
                break;
            case 0:
                r3 += r0e->field998;
                break;
            case 4:
                r3 -= r0e->field998;
                break;
        }

        clFieldPC * r0f = r0e->field38;
        r0f->prevX = r0f->posX = r2;
        r0f->prevY = r0f->posY = r3;
    }

    (*r6)->func_ov004_020c1df8(0);
}

// MATCHED 100%
void clField::func_ov004_02096980() {
    u32 r2;
    switch (data_ov003_02073600[this->fieldc0].field0_2) {
        case 0x45:
            r2 = 0x6030;
            break;
        case 0x140:
            r2 = 0x6038;
            break;
        case 0x268:
            r2 = 0x603a;
            break;
        case 0x19f:
        case 0x1a0:
        case 0x1a1:
            r2 = 0x602e;
            break;
        case 0x194:
            r2 = 0x6031;
            break;
        case 0x13f:
            r2 = 0x6032;
            break;
        case 0x146:
        case 0x18a:
            r2 = 0x6033;
            break;
        case 0x44:
        case 0x197:
            r2 = 0x6034;
            break;
        case 0x1ed:
        case 0x1ee:
        case 0x1ef:
        case 0x1f0:
            r2 = 0x6035;
            break;
        case 0x260:
        case 0x261:
        case 0x262:
        case 0x265:
        case 0x266:
            r2 = 0x6036;
            break;
        case 0x267:
            r2 = 0x602f;
            break;
        case 0x263:
            r2 = 0x6037;
            break;
        case 0x198:
            r2 = 0x6039;
            break;
    }

    gameWork.field2e4[r2 & 0xfff]++;
}

// MATCHED 100%
u32 clField::func_ov004_02096bcc(clFieldPC * param1) {
    if (param1->getChrType() != 1 && data_ov004_0210fda8->field6c->field10_0 != this->unk_virtual_04()) {
        return 0x27;
    } else {
        return param1->unk_virtual_06();
    }
}

// MATCHED 100%
void clField::func_ov004_02096c3c() {
    clFieldChr * r4;
    clFieldChr * r5;

    clFieldCtrlMario * r6 = (clFieldCtrlMario *)data_ov004_0210fda8->field6c->field00[0];
    clFieldPC * r7 = r6->field04;
    r4 = r6->func_ov004_02088dd4();
    clFieldPC * r8 = r6->field38;
    r5 = r6->func_ov004_02088ddc();

    r4->prevX = r4->posX;
    r4->prevY = r4->posY;
    r4->prevZ = r4->posZ;
    r5->prevX = r5->posX;
    r5->prevY = r5->posY;
    r5->prevZ = r5->posZ;

    r4->playAnime(0, -1, 1, TRUE);
    r4->cellAnime->fieldc0_6 = 1;
    r5->playAnime(1, -1, 1, TRUE);
    r5->cellAnime->fieldc0_6 = 1;

    if (r6->field10_2) {
        switch (r7->field3f0_0) {
            case 0:
                if (!r7->field454_1) {
                    r5->posX = data_ov003_02073600[r6->room].field4_20 << FX32_SHIFT;
                    r5->posY = data_ov003_02073600[r6->room].field8_0 << FX32_SHIFT;
                    r5->posZ = 0;

                    if (data_ov003_02073600[r6->room].field0_0 != 1) {
                        r5->posX += FX_Mul(r7->posX, FX32_CONST(0.1));
                        r5->posY += FX_Mul(r7->posY - r7->posZ, FX32_CONST(0.1));
                    }

                    r4->posX = r5->posX;
                    r4->posY = r5->posY - FX32_CONST(16);
                    r4->posZ = 0;
                    r4->cellAnime->flipX = r7->facing > 4;
                    r5->cellAnime->flipX = !r4->cellAnime->flipX;
                    break;
                }
            case 4:
                r4->posX = data_ov003_02073600[r6->room].field4_20 << FX32_SHIFT;
                r4->posY = data_ov003_02073600[r6->room].field8_0 << FX32_SHIFT;
                r4->posZ = 0;

                if (data_ov003_02073600[r6->room].field0_0 != 1) {
                    r4->posX += FX_Mul(r7->posX, FX32_CONST(0.1));
                    r4->posY += FX_Mul(r7->posY - r7->posZ, FX32_CONST(0.1));
                }

                r5->posX = r4->posX;
                r5->posY = r4->posY - FX32_CONST(16);
                r5->posZ = 0;
                r4->cellAnime->flipX = r7->facing > 4;
                r5->cellAnime->flipX = !r4->cellAnime->flipX;
                break;
            case 1:
            case 6:
                r5->posX = data_ov003_02073600[r6->room].field4_20 << FX32_SHIFT;
                r5->posY = data_ov003_02073600[r6->room].field8_0 << FX32_SHIFT;
                r5->posZ = 0;

                if (data_ov003_02073600[r6->room].field0_0 != 1) {
                    r5->posX += FX_Mul(r7->posX, FX32_CONST(0.1));
                    r5->posY += FX_Mul(r7->posY - r7->posZ, FX32_CONST(0.1));
                }

                r4->posX = r5->posX;
                r4->posY = r5->posY - FX32_CONST(16);
                r4->posZ = 0;
                r4->cellAnime->flipX = r7->facing > 4;
                r5->cellAnime->flipX = !r4->cellAnime->flipX;
                break;
            default:
                r4->cellAnime->flipX = r7->facing > 4;
                r5->cellAnime->flipX = r7->facing <= 4;

                if (r6->field10_5 != 0) {
                    r4->posX = (r4->cellAnime->flipX ? FX32_CONST(-4) : FX32_CONST(4)) + (data_ov003_02073600[r7->room].field4_20 << FX32_SHIFT);
                    r4->posY = data_ov003_02073600[r7->room].field8_0 << FX32_SHIFT;
                    r4->posZ = 0;

                    r5->posX = (r5->cellAnime->flipX ? FX32_CONST(-4) : FX32_CONST(4)) + (data_ov003_02073600[r8->room].field4_20 << FX32_SHIFT);
                    r5->posY = data_ov003_02073600[r8->room].field8_0 << FX32_SHIFT;
                    r5->posZ = 0;
                } else {
                    r4->posX = data_ov003_02073600[r7->room].field4_20 << FX32_SHIFT;
                    r4->posY = data_ov003_02073600[r7->room].field8_0 << FX32_SHIFT;
                    r4->posZ = 0;
                    r5->posX = data_ov003_02073600[r8->room].field4_20 << FX32_SHIFT;
                    r5->posY = data_ov003_02073600[r8->room].field8_0 << FX32_SHIFT;
                    r5->posZ = 0;
                }

                if (data_ov003_02073600[r6->room].field0_0 != 1) {
                    r4->posX += FX_Mul(r7->posX, FX32_CONST(0.1));
                    r4->posY += FX_Mul(r7->posY - r7->posZ, FX32_CONST(0.1));
                    r5->posX += FX_Mul(r8->posX, FX32_CONST(0.1));
                    r5->posY += FX_Mul(r8->posY - r8->posZ, FX32_CONST(0.1));
                }
                break;
        }
    } else {
        if (r6->field10_0 && data_ov003_02073600[r7->room].field0_2 == this->fieldc0) {
            r4->posX = data_ov003_02073600[r7->room].field4_20 << FX32_SHIFT;
            r4->posY = data_ov003_02073600[r7->room].field8_0 << FX32_SHIFT;
            r4->posZ = 0;

            if (data_ov003_02073600[r7->room].field0_0 != 1) {
                r4->posX += FX_Mul(r7->posX, FX32_CONST(0.1));
                r4->posY += FX_Mul(r7->posY - r7->posZ, FX32_CONST(0.1));
            }

            r4->cellAnime->flipX = r7->facing > 4;
        }

        if (r6->field10_1 && data_ov003_02073600[r8->room].field0_2 == this->fieldc0) {
            r5->posX = data_ov003_02073600[r8->room].field4_20 << FX32_SHIFT;
            r5->posY = data_ov003_02073600[r8->room].field8_0 << FX32_SHIFT;
            r5->posZ = 0;

            if (data_ov003_02073600[r8->room].field0_0 != 1) {
                r5->posX += FX_Mul(r8->posX, FX32_CONST(0.1));
                r5->posY += FX_Mul(r8->posY - r8->posZ, FX32_CONST(0.1));
            }

            r5->cellAnime->flipX = r8->facing > 4;
        }
    }
}

// MATCHED 100%
void clField::func_ov004_0209767c() {
    UnkStruct_F6C * r3 = data_ov004_0210fda8->field6c;
    if (!r3->field10_0) {
        if (this->fieldc0 == data_ov003_02073600[r3->field00[0]->room].field0_2 && data_ov004_0210fda8->field10c2 == 0) {
            this->func_ov004_02096c3c();
        }
    }
}
