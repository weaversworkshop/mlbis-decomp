// objdiff-target: build/delinks/_dsd_gap@ov004_5.o

#include "globals.h"

#include "ov004/clFieldChr.h"
#include "ov004/clFieldChrPrim.h"

#include "main/heap.h"

#include "ov004/clField.h"

extern "C" {

#include <nitro.h>

#include "main/system.h"

#include "ov003/fieldMath.h"

// --- Extern Data Variables --- //

extern const u8 data_ov003_0207e50c[4];
extern const u8 data_ov003_0207e510[8];

extern const u8 data_ov004_0210bfb8[];
extern s8 data_ov004_0210bfdd[];
extern s8 data_ov004_0210bff4[];
extern const u8 data_ov004_0210c308[];

// --- Variable Definitions --- //

// --- Function Declarations --- //

}

// --- Function Definitions --- //

// MATCHED 100%
clFieldChrPrim::clFieldChrPrim(clFieldBase * param1, u8 param2, UnkStruct_0206b0f4 * param3, u32 param4) : clGuideMapChr(param1, param2, param3, param4) {
    this->field170.field00_0 = 0;
    this->field1b4.field00_0 = 0;
    this->field1fc.field00_0 = 0;

    this->field138 = this->field13c = 0;
    this->field140 = this->field144 = 0;

    this->field228 = this->field22c = 0;

    this->field11c = this->field120 = 0;

    this->field14e_6 = 3;

    this->field245_0 = 0;

    this->fieldd4 = 0;

    this->field112 = this->field114 = this->field116 = this->field11a = -1;

    this->field244 = 0;

    this->field14e_12 = 0;

    this->field154 = 0x2000;
    this->field15c = 0;
    this->field164 = 0x2000;
    this->field16c = -0x2000;

    this->func_ov004_02098a48();

    this->field14e_15 = 0;

    if (param3 == NULL) {
        return;
    }

    this->posX = this->field104 = param3->x << FX32_SHIFT;
    this->posY = this->field10c = param3->y << FX32_SHIFT;

    this->field110 = param3->field08_1;
    this->field118 = param3->field08_8;

    this->field14e_3 = (param3->field06 & 0x8000) ? (param3->field06 & ~0x8000) : 0;
    this->field14e_0 = this->field14e_3;
    this->field14e_14 = param3->field10_0 & param4;

    this->field246_0 = !param3->field10_19;
}

// MATCHED 100%
clFieldChrPrim::~clFieldChrPrim() {}

// MATCHED 100%
void clFieldChrPrim::func_ov007_02115bf4() {
    this->fieldd4 = new(this->field->unk_virtual_13(), NULL, FALSE) clFieldCellAnime;

    this->fieldd4->fieldd4 = this->func_ov004_02097b84();
    this->fieldd4->ofsZ_0 = this->fieldd0;

    this->fieldd4->charHandle = NULL;
}

// MATCHED 100%
s16 clFieldChrPrim::func_ov004_02097b84() {
    return 0x100;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02097b8c() {
    this->clFieldChrPrim::func_ov007_02115bf4();
}

// MATCHED 100%
void clFieldChrPrim::func_ov007_02115c74(UnkStruct_FF8 * param1, UnkStruct_FFC * param2, u32 param3, s16 param4) {
    if (param1->field2d_0) {
        param1 = param1->field04;
    }

    if (param2->field10_0) {
        param2 = param2->field04;
    }

    u16 * r8 = param1->field00->field08_5 ? param2->field08 : NULL;

    this->fieldd4->initAlloc(this->field->unk_virtual_05(), (param3 == 0), this->field->unk_virtual_06(), this->field->unk_virtual_07(), param1->field04Res, param1->field08, param2->field04Raw, r8);

    clFieldCellAnime * anime;
    u16 r2 = this->field14e_14;

    anime = this->fieldd4;
    if (!anime->visible && r2 == 1) {
        anime->loadedCell = -1;
    }

    anime->visible = r2;

    s16 r0 = param4;
    if (r0 == 0) {
        r0 = this->func_ov004_02097b84();
    }

    anime = this->fieldd4;
    anime->fieldd4 = r0;
    anime->speed = anime->fieldd4;

    this->fieldf8 = param1;
    this->fieldfc = param2;

    this->func_ov004_02098668();
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02097ce0(UnkStruct_FF8 * param1, UnkStruct_FFC * param2, s32 param3, BOOL param4, s16 param5) {
    clFieldCellAnime * anime = this->fieldd4;

    if (anime != NULL && anime->state != 0) {
        if (param1->field2d_0) {
            param1 = param1->field04;
        }
        if (param2->field10_0) {
            param2 = param2->field04;
        }

        anime->release();

        this->field->unk_virtual_06()->compact(2);

        if (param3 < 0) {
            param3 = this->fieldd4->getAnim();
        }

        this->fieldd4->initAlloc(this->field->unk_virtual_05(), 1, this->field->unk_virtual_06(), this->field->unk_virtual_07(), param1->field04Res, param1->field08, param2->field04Raw, (param1->field00->field08_5) ? param2->field08 : NULL);
        this->fieldd4->func_ov003_0206a720(param3, -1);

        this->func_ov004_02097e6c(param5);

        this->fieldd4->priorityW = this->fieldd4->basePriorityW;

        this->fieldf8 = param1;
        this->fieldfc = param2;

        if (param4) {
            this->func_ov004_02098668();
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02097e6c(s16 param1) {
    if (param1 == 0) {
        param1 = this->fieldd4->fieldd4;
    }

    clFieldCellAnime * anime = this->fieldd4;
    anime->fieldd4 = param1;
    anime->speed = anime->fieldd4;
}

// MATCHED 100%
void clFieldChrPrim::func_ov007_02115d54() {
    if (this->fieldd4 != NULL && this->fieldd4->state != 0) {
        this->fieldf8 = NULL;
        this->fieldd4->release();
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02097ec0(s32 param1, s32 param2, u32 param3, BOOL param4) {
    if (param3 != 0) {
        clFieldCellAnime * anime = this->fieldd4;
        anime->endMode = 0;
        anime->playCount = -1;
        anime->ended = 0;
    }

    this->fieldd4->func_ov003_0206a720(param1, param2);

    if (param4) {
        this->func_ov004_02098668();
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02097f18() {
    if (this->fieldd3_0) {
        this->field246_2 = this->field246_1;

        if (this->func_ov004_02098014()) {
            this->field246_1 = 1;

            if (this->field14e_14 && this->field245_0 == 0 && this->fieldd3_2 == 0) {
                this->fieldd4->visible = 0;
            }
        } else {
            this->field246_1 = 0;

            if (this->field14e_14 && this->field245_0 == 0 && this->fieldd3_2 == 0) {
                clFieldCellAnime * anime = this->fieldd4;
                if (anime->visible == 0) {
                    anime->loadedCell = -1;
                }
                anime->visible = 1;
            }
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098014() {
    BOOL r1 = TRUE;
    BOOL r14 = TRUE;
    BOOL r12 = TRUE;

    if (this->field138 + (this->field124 >> FX32_SHIFT) < 0x100) {
        if (this->field138 + (this->field128 >> FX32_SHIFT) >= 0) {
            r12 = FALSE;
        }
    }

    if (r12 == FALSE) {
        if (this->field13c + ((this->field12c - this->field134) >> FX32_SHIFT) < 0xc0) {
            r14 = FALSE;
        }
    }

    if (r14 == FALSE) {
        if (this->field13c + (this->field130 >> FX32_SHIFT) + 4 >= 0) {
            r1 = FALSE;
        }
    }

    return r1;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098098() {
    fx32 r1 = this->field130;

    BOOL r2 = FALSE;
    BOOL r3 = FALSE;
    BOOL r14 = FALSE;

    if (systemState.touchpad.x >= this->field138 + (this->field124 >> FX32_SHIFT)
        && systemState.touchpad.x <= this->field138 + (this->field128 >> FX32_SHIFT)) {
            r14 = TRUE;
    }

    if (r14) {
        if (systemState.touchpad.y >= this->field13c + ((this->field12c - this->field134) >> FX32_SHIFT)) {
            r3 = TRUE;
        }
    }

    if (r3) {
        if (systemState.touchpad.y <= this->field13c + (r1 >> FX32_SHIFT)) {
            r2 = TRUE;
        }
    }

    return r2;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209813c() {
    clFieldCellAnime * anime = this->fieldd4;
    if (anime->state != 0) {
        u32 r4 = 0;

        switch (this->field14e_6) {
            case 0: {
                if (anime->playCount <= 0) {
                    r4 = 6;
                }
                break;
            }
            case 4: {
                r4 = 2;
            }
            case 1: {
                if (this->fieldf8->field00->field08_3) {
                    u8 r6 = data_ov003_0207e50c[this->fieldf8->field00->field08_1];
                    if (r6 < (u32)anime->getAnim() && (u32)this->fieldd4->getAnim() < r6 * 2) {
                        r4 = 2;
                    }
                }

                clFieldCellAnime * r2 = this->fieldd4;
                if (r2->playCount == 0 && this->field228 != 0) {
                    r2->endMode = 0;
                    r2->playCount = -1;
                    r2->ended = 0;
                }

                break;
            }
            case 2:
            case 3: {
                if (this->field228 == 1) {
                    r4 = (this->field22a == 0) ? 1 : 2;
                } else if (this->field228 == 0) {
                    if (anime->playCount <= 0) {
                        r4 = 3;
                    }
                }

                break;
            }
            case 5: {
                if (this->field228 == 1) {
                    r4 = (this->field22a == 0) ? 1 : 2;
                } else if (anime->playCount <= 0) {
                    r4 = 3;
                }
            }
        }

        this->fieldd4->speed = this->fieldd4->fieldd4;

        this->func_ov004_020982c0(r4, 1);
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_020982c0(u32 param1, BOOL param2) {
    s32 r4 = this->fieldd4->getAnim();
    s32 r8 = -1;
    bool r9 = false;

    if (param1 == 6) {
        r9 = true;
    } else if (param1 != 0) {
        FieldAnimeRes * r0 = this->fieldf8->field00;

        if (r0->field08_1 == 0) {
            if (param1 == 3) {
                r8 = 0;
                r9 = true;
            }
        } else {
            u8 r1 = data_ov003_0207e50c[r0->field08_1];
            r4 = (r0->field08_1 == 2) ? this->field14e_0 : data_ov003_0207e510[this->field14e_0];

            switch (param1) {
                case 3: {
                    if (r0->field08_3) {
                        r4 += r1;
                    } else {
                        r8 = 0;
                        r9 = true;
                    }
                    break;
                }
                case 5: {
                    if (r0->field08_4) {
                        r4 += r1;
                    }
                }
                case 4: {
                    if (r0->field08_4) {
                        r4 += r1;
                    }

                    if (r0->field08_3) {
                        r4 += r1;
                    }

                    if (r4 != this->fieldd4->getAnim()) {
                        r9 = true;
                    }
                    break;
                }
                case 1: {
                    r8 = 1;
                }
            }
        }

        if (r4 != this->fieldd4->getAnim()) {
            this->func_ov004_02097ec0(r4, r8, 0, param2);
        }
    }

    this->fieldd4->setPaused(r9);
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209843c() {
    if (this->fieldd3_0 || this->field14e_14) {
        this->field138 = this->posX >> FX32_SHIFT;
        this->field13c = this->posY >> FX32_SHIFT;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov007_02115d88() {
    if (this->func_ov004_02098524()) {
        this->field246_7 = 0;

        this->fieldd4->ofsX = (this->field138 + this->field140) << FX32_SHIFT;
        this->fieldd4->ofsY = (this->field13c + this->field144) << FX32_SHIFT;
        this->fieldd4->updateXform();

        if (this->field246_5) {
            this->field230->copyState(this->fieldd4);
            this->field230->updateXform();
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098524() {
    if (this->field14e_14 == 0 || this->fieldd4->state == 0) {
        if (this->fieldd4 != NULL && this->fieldd4->fieldc0_6 == 3) {
            this->fieldd4->mtxDirty = 0;
        }

        return FALSE;
    }

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209857c() {
    if (this->field14e_15 == 0) {
        this->func_ov004_0209afd4();

        if (this->fieldd3_0) {
            this->func_ov004_02098fd0(&this->field170);
            this->func_ov004_02099d80(&this->field1b4);

            this->posX += this->field11c;
            this->posY += this->field120;

            this->func_ov004_0209923c(&this->field170);
            this->func_ov004_02099edc(&this->field1b4);
        }

        if (this->field14e_14) {
            this->func_ov004_0209a968(&this->field1fc);
            this->func_ov004_0209aa54(&this->field1fc);
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098654() {
    this->func_ov004_02098754();
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098668() {
    if (this->fieldf8->field0c == NULL) {
        this->func_ov004_0208fee4();
    } else {
        u32 r0;
        if (this->fieldd4->getAnim() >= this->fieldf8->field2c) {
            r0 = 0;
        } else {
            r0 = this->fieldd4->getAnim();
        }

        UnkStruct_FF8_18 * r3 = &this->fieldf8->field18[this->fieldf8->field24[r0].field02];
        s32 v00 = r3->field00;
        s32 v01 = r3->field01;
        u8 v04 = r3->field04;
        u8 v03 = r3->field03;
        u8 v02 = r3->field02;

        this->field124 = v00 << FX32_SHIFT;
        this->field128 = this->field124 + (v02 << FX32_SHIFT);
        this->field130 = v01 << FX32_SHIFT;
        this->field12c = this->field130 + (-v03 << FX32_SHIFT);
        this->field134 = v04 << FX32_SHIFT;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098728(u8 param1, u8 param2, u8 param3, s8 param4) {
    this->fieldd4->basePriority[0] = param1;
    this->fieldd4->basePriority[1] = param2;
    this->fieldd4->basePriority[2] = param3;
    this->fieldd4->basePriority[3] = param4;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098754() {
    this->field228 = (this->field11c != 0 || this->field120 != 0);
    this->field22c = data_ov004_0210bfb8[this->field228];
}

// MATCHED 100%
void clFieldChrPrim::func_ov003_0206b290() {
    this->field104 = this->posX;
    this->field10c = this->posY;

    this->field13a = this->field138;
    this->field13e = this->field13c;
    this->field142 = this->field140;
    this->field146 = this->field144;

    this->field22a = this->field228;

    this->field14e_3 = this->field14e_0;

    this->field22e = this->field22c;

    this->field11c = this->field120 = 0;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098804(u32 param1, BOOL param2) {
    this->field14e_0 = param1;

    if (this->field14e_6 >= 3) {
        this->field14c = (this->field14e_0 * 2) << FX32_SHIFT;
    }

    if (param2) {
        this->func_ov004_0209813c();
    }
}

// MATCHED 100%
clFieldChrPrim * clFieldChrPrim::func_ov004_02098864() {
    clFieldCellAnime * anime = this->fieldd4;
    if (anime != NULL && anime->state != 0) {
        fx32 r4 = anime->ofsX + this->field124;
        fx32 r5 = anime->ofsX + this->field128;
        fx32 r6 = anime->ofsY + this->field130;
        fx32 r7 = anime->ofsY + this->field12c - this->field134;

        clFieldChrBase ** r8 = this->field->field20;
        s32 r9 = this->field->fieldd1;
        while (r9 != 0) {
            clFieldChrPrim * r0 = (clFieldChrPrim *)(*r8);

            if (this->fieldd0 != r0->fieldd0 && r0->fieldd3_0 && r0->fieldd3_2 == 0 && r0->func_ov003_0206b2d8() != 10) {
                r0 = (clFieldChrPrim *)(*r8);

                if (r0->field14e_14 && this->fieldd4->state != 0 
                    && r4 < r0->fieldd4->ofsX + r0->field128 
                    && r5 > r0->fieldd4->ofsX + r0->field124 
                    && r7 < r0->fieldd4->ofsY + r0->field130 
                    && r6 > r0->fieldd4->ofsY + r0->field12c - r0->field134) {
                    return r0;
                }
            }

            r9--;
            r8++;
        }
    }

    return NULL;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098994(u32 param1) {
    this->field14e_6 = param1;

    if (param1 >= 3) {
        this->field14c = (this->field14e_0 * 2) << FX32_SHIFT;

        if (param1 == 3) {
            this->fieldd4->func_ov003_0206a720(this->fieldd4->getAnim(), 0);
        }
    }

    clFieldCellAnime * anime = this->fieldd4;
    anime->endMode = 0;
    anime->playCount = -1;
    anime->ended = 0;

    this->fieldd4->setPaused(0);
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098a34(fx32 param1, fx32 param2) {
    this->field104 = param1;
    this->posX = param1;

    this->field10c = param2;
    this->posY = param2;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098a48() {
    this->field150 = this->field154;
    this->field158 = this->field15c;
    this->field160 = this->field164;
    this->field168 = this->field16c;

    this->field148 = 0;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098a74(fx32 param1, fx32 param2, fx32 param3, fx32 param4) {
    if (param1 != -1) {
        this->field150 = param1;
    }
    if (param2 != -1) {
        this->field158 = param2;
    }
    if (param3 != -1) {
        this->field160 = param3;
    }
    if (param4 != -1) {
        this->field168 = param4;
    }

    this->field148 = 0;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098ab4(fx32 param1, fx32 param2) {
    this->field11c += param1;
    this->field120 += param2;

    if (this->field11c != 0 || this->field120 != 0) {
        this->field14c = FX_Atan2Idx(this->field120, this->field11c) + 0x4000;

        if (this->field14e_6 > 2 && (param1 != 0 || param2 != 0)) {
            this->field14e_0 = ((this->field14c + 0x1000) / 0x2000) & 7;
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098b58(u32 param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, fx32 param7, u32 param8, u32 param9, UnkStruct_F170 * param10) {
    fx32 r4;
    fx32 r5;
    if (param1 == 1) {
        r4 = param2;
        r5 = param3;
        param2 += this->posX;
        param3 += this->posY;
    } else {
        r4 = param2 - this->posX;
        r5 = param3 - this->posY;
    }

    param10->field00_0 = 0;
    param10->field00_0b = (r4 != 0);
    param10->field00_1 = (r5 != 0);

    if ((param10->field00_0 & 3) == 0) {
        return FALSE;
    }

    param10->field00_3 = 0;
    param10->field00_4 = 0;
    param10->field00_5 = param8;
    param10->field00_6 = 0;
    param10->field00_7 = param9;
    param10->field00_8 = 0;
    param10->field00_14 = 0;

    param10->field18 = this->posX;
    param10->field1c = this->posY;
    param10->field24 = param2;
    param10->field28 = param3;
    param10->field30 = NULL;

    param10->field04 = FX_Atan2Idx(r5, r4) + 0x4000;
    param10->field08 = 0;

    if (param4 != 0) {
        param10->field34 = param4;
        param10->field38 = param5;
        param10->field3c = param6;
        param10->field40 = param7;
    } else {
        param4 = this->field150;

        param10->field34 = param4;
        param10->field38 = this->field158;
        param10->field3c = this->field160;
        param10->field40 = this->field168;
    }

    clampVecLength2D(r4, r5, param4, &param10->field0c, &param10->field10);

    if (param10->field0c == 0) {
        param10->field0c = r4;
    }
    if (param10->field10 == 0) {
        param10->field10 = r5;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098ce8(clGuideMapChr * param1, fx32 param2, fx32 param3, fx32 param4, u32 param5, u32 param6, UnkStruct_F170 * param7) {
    param7->field00_0 = 0;
    param7->field00_0b = (this->posX != param1->posX + param2);
    param7->field00_1 = (this->posY != param1->posY + param3);

    if ((param7->field00_0 & 3) == 0) {
        return FALSE;
    }

    param7->field00_3 = 0;
    param7->field00_4 = 0;
    param7->field00_5 = param5;
    param7->field00_6 = 0;
    param7->field00_7 = param6;
    param7->field00_8 = 0;
    param7->field00_14 = 0;

    param7->field18 = this->posX;
    param7->field1c = this->posY;

    param7->field24 = param2;
    param7->field28 = param3;
    param7->field30 = param1;

    param7->field08 = 0;

    if (param4 != 0) {
        param7->field3c = param4;
        param7->field34 = param4;
        param7->field40 = 0;
        param7->field38 = 0;
    } else {
        param7->field34 = this->field150;
        param7->field38 = this->field158;
        param7->field3c = this->field160;
        param7->field40 = this->field168;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098e0c(u32 param1, s32 param2, s32 param3, s32 param4, u32 param5, u32 param6, UnkStruct_F170 * param7) {
    fx32 r5;
    fx32 r6;
    if (param1 == 1) {
        r5 = param2;
        r6 = param3;
        param2 += this->posX;
        param3 += this->posY;
    } else {
        r5 = param2 - this->posX;
        r6 = param3 - this->posY;
    }

    param7->field00_0 = 3;
    param7->field00_3 = 0;
    param7->field00_4 = 1;
    param7->field00_5 = param5;
    param7->field00_6 = 0;
    param7->field00_7 = param6;
    param7->field00_8 = 0;
    param7->field00_14 = 0;

    param7->field18 = this->posX;
    param7->field1c = this->posY;

    param7->field24 = param2;
    param7->field28 = param3;

    param7->field30 = NULL;

    param7->field04 = FX_Atan2Idx(r6, r5) + 0x4000;
    param7->field08 = 0;

    param7->field34 = param4;

    param7->field0c = r5 / param4;
    param7->field10 = r6 / param4;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02098eec(clGuideMapChr * param1, fx32 param2, fx32 param3, s32 param4, u32 param5, u32 param6, UnkStruct_F170 * param7) {
    param7->field00_0 = 3;
    param7->field00_3 = 0;
    param7->field00_4 = 1;
    param7->field00_5 = param5;
    param7->field00_6 = 0;
    param7->field00_7 = param6;
    param7->field00_8 = 0;
    param7->field00_14 = 0;

    param7->field18 = this->posX;
    param7->field1c = this->posY;

    param7->field24 = param2;
    param7->field28 = param3;

    param7->field30 = param1;

    param7->field08 = 0;

    param7->field34 = param4;

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098f6c(clGuideMapChr * param1, UnkStruct_F170 * param2) {
    if (param2->field00_0) {
        param2->field00_0 = 0;

        if (param1 != NULL) {
            if (param2->field30 != NULL) {
                this->posX = param2->field30->posX + param2->field24;
                this->posY = param2->field30->posY + param2->field28;
            } else {
                this->posX = param2->field24;
                this->posY = param2->field28;
            }
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02098fd0(UnkStruct_F170 * param1) {
    UnkStruct_F170 local1c;
    fx32 r1;
    fx32 r2;
    fx32 r3;
    fx32 r12;

    if (param1->field00_0 != 0 && param1->field00_3 == 0) {
        if (param1->field30 != NULL) {
            local1c.field00_0 = 0;

            r12 = param1->field30->posX;
            r2 = param1->field24;
            r3 = param1->field30->posY;
            r1 = param1->field28;

            if (param1->field00_4 == 0) {
                this->func_ov004_02098b58(0, r12 + r2, r3 + r1, param1->field34, param1->field38, param1->field3c, param1->field40, param1->field00_5, param1->field00_7, &local1c);
            } else {
                s32 r0 = param1->field34 - param1->field08;
                if (r0 <= 0) {
                    r0 = 1;
                }

                this->func_ov004_02098e0c(0, r12 + r2, r3 + r1, r0, param1->field00_5, param1->field00_7, &local1c);
            }

            this->func_ov004_02098fd0(&local1c);
        } else {
            if (param1->field00_4 == 0 && param1->field00_6 != 0) {
                param1->field34 += param1->field40;
                if (param1->field34 < -param1->field40) {
                    param1->field34 = -param1->field40;
                }
                clampVecLength2D(param1->field24 - this->posX, param1->field28 - this->posY, param1->field34, &param1->field0c, &param1->field10);
            }

            if (param1->field00_7) {
                this->func_ov004_02098ab4(param1->field0c, param1->field10);
            } else {
                this->posX += param1->field0c;
                this->posY += param1->field10;
            }

            if (param1->field00_4 == 0 && param1->field00_6 == 0 && param1->field38 > 0 && param1->field34 < param1->field3c) {
                param1->field34 += param1->field38;
                if (param1->field34 > param1->field3c) {
                    param1->field34 = param1->field3c;
                }
                clampVecLength2D(param1->field24 - this->posX, param1->field28 - this->posY, param1->field34, &param1->field0c, &param1->field10);
            }
        }

        param1->field08++;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209923c(UnkStruct_F170 * param1) {
    if (param1->field00_0 != 0 && param1->field00_5 && param1->field00_3 == 0) {
        if (param1->field30 != NULL) {
            if (param1->field00_4 == 0) {
                fx32 r3 = param1->field30->posX + param1->field24;
                if ((r3 <= this->field104 && r3 > this->posX) || (r3 >= this->field104 && r3 < this->posX)) {
                    this->posX = r3;
                }

                fx32 r2 = param1->field30->posY + param1->field28;
                if ((r2 <= this->field10c && r2 > this->posY) || (r2 >= this->field10c && r2 < this->posY)) {
                    this->posY = r2;
                }

                param1->field00_0 = (this->posX != r3 || this->posY != r2);
            } else if (param1->field08 >= param1->field34) {
                this->posX = param1->field30->posX + param1->field24;
                this->posY = param1->field30->posY + param1->field28;
                param1->field00_0 = 0;
            }
        } else if (param1->field00_4 == 0) {
            if (param1->field00_0b) {
                fx32 r2 = param1->field24;
                if ((param1->field18 > r2 && this->posX <= r2) || (param1->field18 < r2 && this->posX >= r2)) {
                    this->posX = r2;
                    param1->field00_0b = 0;
                }
            }

            if (param1->field00_1) {
                fx32 r2 = param1->field28;
                if ((param1->field1c > r2 && this->posY <= r2) || (param1->field1c < r2 && this->posY >= r2)) {
                    this->posY = r2;
                    param1->field00_1 = 0;
                }
            }

            if (param1->field00_0 != 0 && param1->field40 < 0) {
                s32 r1;
                s32 r2 = param1->field34;
                s32 r4 = 0;

                r1 = r2;
                do {
                    r1 -= r2;
                    r4 += r1;
                } while (r1 > 0);

                fx32 r12 = param1->field28 - this->posY;
                fx32 r0 = param1->field24 - this->posX;
                param1->field00_6 = (r4 >= FX_Sqrt(FX_Mul(r0, r0) + FX_Mul(r12, r12)));
            }
        } else if (param1->field08 >= param1->field34) {
            this->posX = param1->field24;
            this->posY = param1->field28;
            param1->field00_0 = 0;
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_020994ec(u32 param1, fx32 param2, fx32 param3, u32 param4, s32 param5, fx32 param6, fx32 param7, fx32 param8, fx32 param9, s32 param10, fx32 param11, u32 param12, u32 param13, UnkStruct_F1B4 * param14) {
    if (param1 == 1) {
        param2 += this->posX;
        param3 += this->posY;
    }

    s32 r4 = (u16)(FX_Atan2Idx(this->posY - param3, this->posX - param2) + 0x4000);

    s32 r12;
    s32 r14;
    if (param4 == 1) {
        r14 = param5;
        r12 = param5 * param10 + r4;
    } else {
        r12 = (u16)param5;
        if (param10 > 0) {
            r14 = r12 - r4;
        } else {
            r14 = r4 - r12;
        }
        if (r14 < 0) {
            r14 += 0x10000;
        }
        r14 += param5 & 0xFFFF0000;
    }

    if ((this->posX == param2 && this->posY == param3) || r14 == 0) {
        return FALSE;
    }

    param14->field00_0 = 1;
    param14->field00_1 = 0;
    param14->field00_2 = 0;
    param14->field00_3 = param12;
    param14->field00_4 = 0;
    param14->field34 = NULL;
    param14->field04 = 0;
    param14->field01 = param10;
    param14->field00_5 = param13;
    param14->field28 = param2;
    param14->field2c = param3;
    param14->field08 = param14->field10 = r4;
    param14->field0c = r12;
    param14->field14 = r14;
    param14->field18 = param11;

    fx32 r4b = vecLength2D(this->posX - param2, this->posY - param3);
    fx32 r6 = FX_SinIdx((u16)((u16)r4 - 0x4000));
    if (r6 < 0) {
        r6 = -r6;
    }

    fx32 r2 = r4b + FX_Mul(r4b, FX_Mul(FX_Inv(param11) - FX32_ONE, r6));
    param14->field1c = r2;
    param14->field20 = FX_Mul(r2, param11);
    param14->field24 = ellipseCircumference(param14->field1c, param14->field20);

    if (param6 != 0) {
        param14->field38 = param6;
        param14->field3c = param7;
        param14->field40 = param8;
        param14->field44 = param9;
    } else {
        param14->field38 = this->field150;
        param14->field3c = this->field158;
        param14->field40 = this->field160;
        param14->field44 = this->field168;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_0209973c(clGuideMapChr * param1, fx32 param2, fx32 param3, u32 param4, s32 param5, s32 param6, s32 param7, fx32 param8, u32 param9, u32 param10, UnkStruct_F1B4 * param11) {
    s32 r9 = (u16)(FX_Atan2Idx(this->posY - param1->posY, this->posX - param1->posX) + 0x4000);

    s32 r0;
    s32 r1;
    if (param4 == 1) {
        r1 = param5;
        r0 = param5 * param7 + r9;
    } else {
        r0 = (u16)param5;
        if (param7 > 0) {
            r1 = r0 - r9;
        } else {
            r1 = r9 - r0;
        }
        if (r1 < 0) {
            r1 += 0x10000;
        }
        r1 += param5 & 0xFFFF0000;
    }

    param11->field00_0 = 1;
    param11->field00_1 = 0;
    param11->field00_2 = 0;
    param11->field00_3 = param9;
    param11->field00_4 = 0;
    param11->field34 = param1;
    param11->field04 = 0;
    param11->field01 = param7;
    param11->field00_5 = param10;
    param11->field28 = param2;
    param11->field2c = param3;
    param11->field08 = param11->field10 = r9;
    param11->field0c = r0;
    param11->field14 = r1;
    param11->field18 = param8;
    param11->field38 = param11->field40 = param6;
    param11->field3c = param11->field44 = 0;

    fx32 r5 = vecLength2D(this->posX - param1->posX, this->posY - param1->posY);
    fx32 r6 = FX_SinIdx((u16)((u16)r9 - 0x4000));
    if (r6 < 0) {
        r6 = -r6;
    }

    fx32 r2 = r5 + FX_Mul(r5, FX_Mul(FX_Inv(param8) - FX32_ONE, r6));
    param11->field1c = r2;
    param11->field20 = FX_Mul(r2, param8);
    param11->field24 = ellipseCircumference(param11->field1c, param11->field20);

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02099930(u32 param1, fx32 param2, fx32 param3, u32 param4, s32 param5, s32 param6, s32 param7, fx32 param8, u32 param9, u32 param10, UnkStruct_F1B4 * param11) {
    if (param1 == 1) {
        param2 += this->posX;
        param3 += this->posY;
    }

    s32 r4 = (u16)(FX_Atan2Idx(this->posY - param3, this->posX - param2) + 0x4000);

    s32 r3;
    s32 r5;
    if (param4 == 1) {
        r5 = param5;
        r3 = param5 * param7 + r4;
    } else {
        r3 = (u16)param5;
        if (param7 > 0) {
            r5 = r3 - r4;
        } else {
            r5 = r4 - r3;
        }
        if (r5 < 0) {
            r5 += 0x10000;
        }
        r5 += param5 & 0xFFFF0000;
    }

    param11->field00_0 = 1;
    param11->field00_1 = 0;
    param11->field00_2 = 1;
    param11->field00_3 = param9;
    param11->field00_4 = 0;
    param11->field34 = NULL;
    param11->field04 = 0;
    param11->field01 = param7;
    param11->field00_5 = param10;
    param11->field28 = param2;
    param11->field2c = param3;
    param11->field08 = param11->field10 = r4;
    param11->field0c = r3;
    param11->field14 = r5;
    param11->field3c = param6;
    param11->field18 = param8;

    fx32 r4b = vecLength2D(this->posX - param2, this->posY - param3);
    fx32 r7 = FX_SinIdx((u16)((u16)r4 - 0x4000));
    if (r7 < 0) {
        r7 = -r7;
    }

    fx32 r2 = r4b + FX_Mul(r4b, FX_Mul(FX_Inv(param8) - FX32_ONE, r7));
    param11->field1c = r2;
    param11->field20 = FX_Mul(r2, param8);

    fx32 r0 = ellipseCircumference(param11->field1c, param11->field20);
    param11->field24 = r0;
    param11->field38 = FX_Mul(r0, r5) / (param6 * 16);

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_02099b3c(clGuideMapChr * param1, fx32 param2, fx32 param3, u32 param4, s32 param5, s32 param6, s32 param7, fx32 param8, u32 param9, u32 param10, UnkStruct_F1B4 * param11) {
    s32 r4 = (u16)(FX_Atan2Idx(this->posY - param1->posY, this->posX - param1->posX) + 0x4000);

    s32 r3;
    s32 r5;
    if (param4 == 1) {
        r5 = param5;
        r3 = param5 * param7 + r4;
    } else {
        r3 = (u16)param5;
        if (param7 > 0) {
            r5 = r3 - r4;
        } else {
            r5 = r4 - r3;
        }
        if (r5 < 0) {
            r5 += 0x10000;
        }
        r5 += param5 & 0xFFFF0000;
    }

    param11->field00_0 = 1;
    param11->field00_1 = 0;
    param11->field00_2 = 1;
    param11->field00_3 = param9;
    param11->field00_4 = 0;
    param11->field34 = param1;
    param11->field04 = 0;
    param11->field01 = param7;
    param11->field00_5 = param10;
    param11->field28 = param2;
    param11->field2c = param3;
    param11->field08 = param11->field10 = r4;
    param11->field0c = r3;
    param11->field14 = r5;
    param11->field3c = param6;
    param11->field18 = param8;

    fx32 r4b = vecLength2D(this->posX - param1->posX, this->posY - param1->posY);
    fx32 r7 = FX_SinIdx((u16)((u16)r4 - 0x4000));
    if (r7 < 0) {
        r7 = -r7;
    }

    fx32 r2 = r4b + FX_Mul(r4b, FX_Mul(FX_Inv(param8) - FX32_ONE, r7));
    param11->field1c = r2;
    param11->field20 = FX_Mul(r2, param8);

    fx32 r0 = ellipseCircumference(param11->field1c, param11->field20);
    param11->field24 = r0;
    param11->field38 = FX_Mul(r0, r5) / (param6 * 16);

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02099d44(u32 param1, UnkStruct_F1B4 * param2) {
    if (param2->field00_0) {
        param2->field00_0 = 0;

        if (param1 != 0) {
            param2->field10 = param2->field0c;

            this->func_ov004_02099ff0(&this->posX, &this->posY, param2);
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02099d80(UnkStruct_F1B4 * param1) {
    if (param1->field00_0 && !param1->field00_1) {
        if (!param1->field00_2 && param1->field00_4) {
            param1->field38 += param1->field44;
            if (param1->field38 < -param1->field44) {
                param1->field38 = -param1->field44;
            }
        }

        fx32 r0 = FX_Div(0x10000, FX_Div(param1->field24, param1->field38));
        param1->field10 += r0 * param1->field01;
        param1->field14 -= r0;

        fx32 local04;
        fx32 local00;
        this->func_ov004_02099ff0(&local04, &local00, param1);

        if (param1->field00_5) {
            this->func_ov004_02098ab4(local04 - this->posX, local00 - this->posY);
        } else {
            this->posX = local04;
            this->posY = local00;
        }

        if (!param1->field00_2 && !param1->field00_4 && param1->field3c > 0 && param1->field38 < param1->field40) {
            param1->field38 += param1->field3c;
            if (param1->field38 > param1->field40) {
                param1->field38 = param1->field40;
            }
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02099edc(UnkStruct_F1B4 * param1) {
    if (param1->field00_0 && !param1->field00_1) {
        if (param1->field00_3) {
            if (!param1->field00_2) {
                if (param1->field14 <= 0) {
                    param1->field10 = param1->field0c;

                    this->func_ov004_02099ff0(&this->posX, &this->posY, param1);
                    param1->field00_0 = 0;
                } else if (param1->field44 < 0) {
                    s32 r0 = param1->field38;
                    s32 r1 = 0;
                    do {
                        r0 += param1->field44;
                        r1 += r0;
                    } while (r0 > 0);

                    param1->field00_4 = (FX_Div(0x10000, FX_Div(param1->field24, r1)) >= param1->field14);
                }
            } else if (param1->field04 == param1->field3c) {
                param1->field10 = param1->field0c;

                this->func_ov004_02099ff0(&this->posX, &this->posY, param1);
                param1->field00_0 = 0;
            }
        }

        param1->field04++;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_02099ff0(fx32 * param1, fx32 * param2, UnkStruct_F1B4 * param3) {
    *param1 = FX_Mul(param3->field1c, FX_CosIdx((u16)(param3->field10 - 0x4000)));
    *param2 = FX_Mul(FX_Mul(param3->field1c, FX_SinIdx((u16)(param3->field10 - 0x4000))), param3->field18);

    if (param3->field34 != NULL) {
        *param1 += param3->field34->posX;
        *param2 += param3->field34->posY;
    } else {
        *param1 += param3->field28;
        *param2 += param3->field2c;
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_0209a0e0(u32 param1, fx32 * param2, fx32 * param3) {
    u16 r0 = systemState.inputState.hold;
    u16 r2 = systemState.inputState.press;

    if (param1 != 0) {
        if (r0 & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            if (r2 & PAD_BUTTON_A) {
                r0 &= ~PAD_BUTTON_Y; 
            } else if (r2 & PAD_BUTTON_Y) {
                r0 &= ~PAD_BUTTON_A;
            }

            if (r2 & PAD_BUTTON_B) {
                r0 &= ~PAD_BUTTON_X;
            } else if (r2 & PAD_BUTTON_X) {
                r0 &= ~PAD_BUTTON_B;
            }

            if ((r0 & (PAD_BUTTON_A | PAD_BUTTON_Y)) == (PAD_BUTTON_A | PAD_BUTTON_Y)) {
                if (this->field104 > this->posX) {
                    r0 &= ~PAD_BUTTON_A;
                } else {
                    r0 &= ~PAD_BUTTON_Y;
                }
            }

            if ((r0 & (PAD_BUTTON_B | PAD_BUTTON_X)) == (PAD_BUTTON_B | PAD_BUTTON_X)) {
                if (this->field10c > this->posY) {
                    r0 &= ~PAD_BUTTON_B;
                } else {
                    r0 &= ~PAD_BUTTON_X;
                }
            }

            switch (r0 & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
                case PAD_BUTTON_X:
                    r0 = 0;
                    break;
                case PAD_BUTTON_X | PAD_BUTTON_A:
                    r0 = 1;
                    break;
                case PAD_BUTTON_A:
                    r0 = 2;
                    break;
                case PAD_BUTTON_A | PAD_BUTTON_B:
                    r0 = 3;
                    break;
                case PAD_BUTTON_B:
                    r0 = 4;
                    break;
                case PAD_BUTTON_B | PAD_BUTTON_Y:
                    r0 = 5;
                    break;
                case PAD_BUTTON_Y:
                    r0 = 6;
                    break;
                case PAD_BUTTON_X | PAD_BUTTON_Y:
                    r0 = 7;
                    break;
                default:
                    r0 = 0xff;
                    break;
            }
        } else {
            r0 = 0xff;
        }
    } else {
        r0 = (r0 & 0xf0) >> 4;
        r0 = data_ov004_0210c308[r0];
    }

    if (r0 == 0xff) {
        return FALSE;
    }

    dir8ToVec(r0, this->field150, param2, param3);

    this->func_ov004_02098ab4(*param2, *param3);

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209a2f0(u32 param1) {
    fx32 r2;
    fx32 r3;

    if (this->func_ov004_0209a0e0(param1, &r2, &r3)) {
        this->func_ov004_02098e0c(1, r2, r3, 1, 1, 1, &this->field170);
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_0209a344(u32 param1, s16 param2, s16 param3, s32 param4, s32 param5, UnkStruct_F1FC * param6) {
    if (param1 == 1) {
        clFieldCellAnime * anime = this->fieldd4;
        param2 += anime->scaleX;
        param3 += anime->scaleY;
    }

    param6->field00_0c = (param2 != this->fieldd4->scaleX);
    param6->field00_1 = (param3 != this->fieldd4->scaleY);
    if (param6->field00_0b == 0) {
        return FALSE;
    }

    param6->field00_3 = 0;
    param6->field00_5 = 0;
    param6->field24 = 0;
    param6->field14 = this->fieldd4->scaleX;
    param6->field16 = this->fieldd4->scaleY;
    param6->field1c = param2;
    param6->field1e = param3;

    if (param6->field00_0c) {
        BOOL r6 = TRUE;
        BOOL r1 = FALSE;
        if (param2 > this->fieldd4->scaleX && param4 < 0) {
            r1 = TRUE;
        }
        if (!r1) {
            if (param2 >= this->fieldd4->scaleX || param4 <= 0) {
                r6 = FALSE;
            }
        }
        if (r6) {
            param4 = -param4;
        }
    } else {
        param4 = 0;
    }
    param6->field08 = param4;

    if (param6->field00_1) {
        BOOL r2 = TRUE;
        BOOL r1 = FALSE;
        if (param3 > this->fieldd4->scaleY && param5 < 0) {
            r1 = TRUE;
        }
        if (!r1) {
            if (param3 >= this->fieldd4->scaleY || param5 <= 0) {
                r2 = FALSE;
            }
        }
        if (r2) {
            param5 = -param5;
        }
    } else {
        param5 = 0;
    }
    param6->field0a = param5;

    this->fieldd4->fieldc0_7 = 0;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_0209a4f4(u32 param1, s16 param2, s16 param3, s32 param4, s32 param5, UnkStruct_F1FC * param6) {
    if (param1 == 1) {
        param6->field08 = param2 / param4;
        param6->field0a = param3 / param5;
        param2 += this->fieldd4->scaleX;
        param3 += this->fieldd4->scaleY;
    } else {
        param6->field08 = (param2 - this->fieldd4->scaleX) / param4;
        param6->field0a = (param3 - this->fieldd4->scaleY) / param5;
    }

    param6->field00_0b = 3;
    param6->field00_3 = 0;
    param6->field00_5 = 1;

    param6->field24 = 0;

    param6->field14 = this->fieldd4->scaleX;
    param6->field16 = this->fieldd4->scaleY;

    param6->field1c = param2;
    param6->field1e = param3;

    param6->field02 = param4;
    param6->field04 = param5;

    this->fieldd4->fieldc0_7 = 0;

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209a600(BOOL param1, UnkStruct_F1FC * param2) {
    if (param2->field00_0b != 0) {
        param2->field00_0b = 0;

        if (param1 != 0) {
            bool r1 = false;
            bool r12 = false;
            bool r14 = false;

            this->fieldd4->scaleX = param2->field1c;
            this->fieldd4->scaleY = param2->field1e;

            this->fieldd4->fieldc0_6 = 1;

            if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                r14 = true;
            }
            if (r14) {
                if (this->fieldd4->scaleX == 0x1000) {
                    r12 = true;
                }
            }
            if (r12) {
                if (this->fieldd4->scaleY == 0x1000) {
                    r1 = true;
                }
            }

            this->fieldd4->fieldc0_7 = r1;
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_0209a6b4(u32 param1, s32 param2, s32 param3, s32 param4, u32 param5, UnkStruct_F1FC * param6) {
    u16 r1;
    s32 r12;
    if (param1 == 1) {
        r12 = param2;
        r1 = param2 * param4 + this->fieldd4->rot;
    } else {
        r1 = param2;

        if (param4 > 0) {
            r12 = r1 - this->fieldd4->rot;
        } else {
            r12 = this->fieldd4->rot - r1;
        }
    
        if (r12 < 0) {
            r12 += 0x10000;
        }

        r12 += param2 & 0xFFFF0000;
    }

    param6->field00_2 = (r12 != 0);
    if (param6->field00_2 == 0) {
        return FALSE;
    }

    param6->field00_4 = 0;
    param6->field00_6 = 0;

    param6->field28 = 0;

    param6->field18 = this->fieldd4->rot;
    param6->field20 = r1;

    param6->field00_7 = param5;

    param6->field0c = param3 * param4;
    param6->field10 = r12;

    this->fieldd4->fieldc0_7 = 0;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::func_ov004_0209a7c8(u32 param1, s32 param2, s32 param3, s32 param4, u32 param5, UnkStruct_F1FC * param6) {
    u16 r12;
    s32 r4;
    if (param1 == 1) {
        r4 = param2;
        r12 = param2 * param4 + this->fieldd4->rot;
    } else {
        r12 = param2;

        if (param4 > 0) {
            r4 = r12 - this->fieldd4->rot;
        } else {
            r4 = this->fieldd4->rot - r12;
        }

        if (r4 < 0) {
            r4 += 0x10000;
        }

        r4 += param2 & 0xFFFF0000;
    }

    param6->field00_2 = 1;
    param6->field00_4 = 0;
    param6->field00_6 = 1;

    param6->field28 = 0;

    param6->field18 = this->fieldd4->rot;
    param6->field20 = r12;

    param6->field06 = param3;

    param6->field00_7 = param5;

    param6->field0c = r4 * param4 / param3;
    param6->field10 = r4;

    this->fieldd4->fieldc0_7 = 0;

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209a8c0(BOOL param1, UnkStruct_F1FC * param2) {
    if (param2->field00_2 != 0) {
        param2->field00_2 = 0;

        if (param1) {
            bool r1 = false;
            bool r12 = false;
            bool r14 = false;

            this->fieldd4->rot = param2->field20;
            this->fieldd4->fieldc0_6 = 1;

            if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                r14 = true;
            }
            if (r14) {
                if (this->fieldd4->scaleX == 0x1000) {
                    r12 = true;
                }
            }
            if (r12) {
                if (this->fieldd4->scaleY == 0x1000) {
                    r1 = true;
                }
            }
            this->fieldd4->fieldc0_7 = r1;
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209a968(UnkStruct_F1FC * param1) {
    if (param1->field00_0b && !param1->field00_3) {
        this->fieldd4->scaleX += (param1->field00_0c) ? param1->field08 : 0;
        this->fieldd4->scaleY += (param1->field00_1) ? param1->field0a : 0;

        this->fieldd4->fieldc0_6 = 1;

        param1->field24++;
    }

    if (param1->field00_2 && !param1->field00_4) {
        this->fieldd4->rot += param1->field0c;

        this->fieldd4->fieldc0_6 = 1;

        param1->field10 -= (param1->field0c >= 0) ? param1->field0c : -param1->field0c;

        param1->field28++;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209aa54(UnkStruct_F1FC * param1) {
    if (param1->field00_0b != 0 && param1->field00_3 == 0) {
        if (param1->field00_5 == 0) {
            if (param1->field00_0c) {
                if ((param1->field14 > param1->field1c && this->fieldd4->scaleX <= param1->field1c) || (param1->field14 < param1->field1c && this->fieldd4->scaleX >= param1->field1c)) {
                    bool r1 = false;
                    bool r12 = false;
                    bool r14 = false;

                    this->fieldd4->scaleX = param1->field1c;
                    this->fieldd4->fieldc0_6 = 1;
                    param1->field00_0c = 0;

                    if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                        r14 = true;
                    }
                    if (r14) {
                        if (this->fieldd4->scaleX == 0x1000) {
                            r12 = true;
                        }
                    }
                    if (r12) {
                        if (this->fieldd4->scaleY == 0x1000) {
                            r1 = true;
                        }
                    }
                    this->fieldd4->fieldc0_7 = r1;
                }
            }

            if (param1->field00_1) {
                if ((param1->field16 > param1->field1e && this->fieldd4->scaleY <= param1->field1e) || (param1->field16 < param1->field1e && this->fieldd4->scaleY >= param1->field1e)) {
                    bool r1 = false;
                    bool r12 = false;
                    bool r14 = false;

                    this->fieldd4->scaleY = param1->field1e;
                    this->fieldd4->fieldc0_6 = 1;
                    param1->field00_1 = 0;

                    if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                        r14 = true;
                    }
                    if (r14) {
                        if (this->fieldd4->scaleX == 0x1000) {
                            r12 = true;
                        }
                    }
                    if (r12) {
                        if (this->fieldd4->scaleY == 0x1000) {
                            r1 = true;
                        }
                    }
                    this->fieldd4->fieldc0_7 = r1;
                }
            }
        } else {
            if (param1->field24 == param1->field02) {
                bool r1 = false;
                bool r12 = false;
                bool r14 = false;

                this->fieldd4->scaleX = param1->field1c;
                this->fieldd4->fieldc0_6 = 1;
                param1->field00_0c = 0;

                if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                    r14 = true;
                }
                if (r14) {
                    if (this->fieldd4->scaleX == 0x1000) {
                        r12 = true;
                    }
                }
                if (r12) {
                    if (this->fieldd4->scaleY == 0x1000) {
                        r1 = true;
                    }
                }
                this->fieldd4->fieldc0_7 = r1;
            }

            if (param1->field24 == param1->field04) {
                bool r1 = false;
                bool r12 = false;
                bool r14 = false;

                this->fieldd4->scaleY = param1->field1e;
                this->fieldd4->fieldc0_6 = 1;
                param1->field00_1 = 0;

                if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                    r14 = true;
                }
                if (r14) {
                    if (this->fieldd4->scaleX == 0x1000) {
                        r12 = true;
                    }
                }
                if (r12) {
                    if (this->fieldd4->scaleY == 0x1000) {
                        r1 = true;
                    }
                }
                this->fieldd4->fieldc0_7 = r1;
            }
        }
    }

    if (param1->field00_2 && param1->field00_4 == 0 && param1->field00_7) {
        if (param1->field00_6 == 0) {
            if (param1->field10 <= 0) {
                bool r1 = false;
                bool r12 = false;
                bool r14 = false;

                this->fieldd4->rot = param1->field20;
                this->fieldd4->fieldc0_6 = 1;
                param1->field00_2 = 0;

                if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                    r14 = true;
                }
                if (r14) {
                    if (this->fieldd4->scaleX == 0x1000) {
                        r12 = true;
                    }
                }
                if (r12) {
                    if (this->fieldd4->scaleY == 0x1000) {
                        r1 = true;
                    }
                }
                this->fieldd4->fieldc0_7 = r1;
            }
        } else {
            if (param1->field28 == param1->field06) {
                bool r1 = false;
                bool r12 = false;
                bool r14 = false;

                this->fieldd4->rot = param1->field20;
                this->fieldd4->fieldc0_6 = 1;
                param1->field00_2 = 0;

                if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
                    r14 = true;
                }
                if (r14) {
                    if (this->fieldd4->scaleX == 0x1000) {
                        r12 = true;
                    }
                }
                if (r12) {
                    if (this->fieldd4->scaleY == 0x1000) {
                        r1 = true;
                    }
                }
                this->fieldd4->fieldc0_7 = r1;
            }
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209aed8(u32 param1, s8 * param2, s32 param3, void (clFieldChrPrim::*param4)(void), void (clFieldChrPrim::*param5)(void)) {
    this->field245_0 = param1;

    this->field230b = param4;
    this->field238 = param5;

    if (param1 == 3) {
        this->field240 = (param2 == NULL) ? data_ov004_0210bfdd : param2+1;
        this->field244b = *this->field240++;
        this->field245_2 = 0;

        (this->*this->field238)();
    } else {
        this->field240 = (param2 == NULL) ? data_ov004_0210bff4 : param2 + param3-2;
        this->field244b = *this->field240--;
        this->field245_2 = 1;

        (this->*this->field230b)();
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209afd4() {
    if (this->field245_0 != 0 && !this->field245_3) {
        if (--this->field244b == 0) {
            if (*this->field240 > 0) {
                this->field244b = *this->field240;
                this->field240 += (this->field245_0 == 3) ? 1 : -1;
            } else {
                switch (this->field245_0) {
                    case 2: {
                        this->fieldd3_0 = 1;
                    }
                    case 1: {
                        this->func_ov004_0209b140(1);
                        break;
                    }
                    case 3: {
                        this->func_ov004_0209b140(0);
                    }
                }

                this->field245_0 = 0;
            }

            if (this->field245_2) {
                (this->*this->field238)();
            } else {
                (this->*this->field230b)();
            }

            this->field245_2 ^= 1;
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209b140(u32 param1) {
    this->field14e_14 = param1;

    clFieldCellAnime * anime = this->fieldd4;
    if (anime != NULL) {
        if (!anime->visible && param1 == 1) {
            anime->loadedCell = -1;
        }

        anime->visible = param1;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209b188() {
    clFieldCellAnime * anime = this->fieldd4;
    if (!anime->visible) {
        anime->loadedCell = -1;
    }

    anime->visible = 1;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209b1a8() {
    this->fieldd4->visible = 0;
}

// MATCHED 100%
void clFieldChrPrim::func_ov003_0206b2cc() {
    this->clFieldChrBase::func_ov003_0206b2cc();

    clFieldCellAnime * anime = this->fieldd4;

    if (anime->state == 0) {
        this->fieldd4b.field11_6 = 1;
        this->fieldd4b.field11_7 = 0;
    } else {
        this->fieldd4b.field00 = anime->anim;
        this->fieldd4b.field02 = anime->frame;
        this->fieldd4b.field04 = anime->frameTimer;
        this->fieldd4b.field08 = anime->animTime;
        this->fieldd4b.field0c = anime->speed;
        this->fieldd4b.field0e = anime->endMode;
        this->fieldd4b.field0f = anime->playCount;

        this->fieldd4b.field10_0 = anime->fieldc0_4;
        this->fieldd4b.field10_2 = anime->ended;
        this->fieldd4b.field10_3 = anime->paused;

        this->fieldd4b.field12 = anime->rot;
        this->fieldd4b.field14 = anime->scaleX;
        this->fieldd4b.field18 = anime->scaleY;
        this->fieldd4b.field1c = anime->ofsZ;

        this->fieldd4b.field20 = anime->basePriorityW;

        this->fieldd4b.field10_4 = anime->fieldc0_0;

        this->fieldd4b.field11_0 = anime->perFrame;
        this->fieldd4b.field11_7 = 1;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov003_0206b2d4() {
    if (!this->fieldd4b.field11_7) {
        if (this->fieldd4b.field11_6) {
            this->func_ov004_02097b8c();
        }

        return;
    }

    s16 r7 = this->fieldd4b.field00;
    s16 r8 = this->fieldd4b.field02;

    this->func_ov004_02097b8c();
    this->fieldd4->initAlloc(this->field->unk_virtual_05(), this->fieldd4b.field11_0, this->field->unk_virtual_06(), this->field->unk_virtual_07(), this->fieldf8->field04Res, this->fieldf8->field08, this->fieldfc->field04Raw, (this->fieldf8->field00->field08_5) ? this->fieldfc->field08 : NULL);
    this->fieldd4->func_ov003_0206a720(r7, r8);

    clFieldCellAnime * r1 = this->fieldd4;
    s16 r0 = this->fieldd4b.field0c;

    r1->fieldd4 = r0;
    r1->speed = r0;

    this->fieldd4->setPaused(this->fieldd4b.field10_3);

    r0 = this->field14e_14;
    r1 = this->fieldd4;

    if (!r1->visible && r0 == 1) {
        r1->loadedCell = -1;
    }
    r1->visible = r0;

    this->fieldd4->endMode = this->fieldd4b.field0e;
    this->fieldd4->playCount = this->fieldd4b.field0f;

    this->fieldd4->ended = this->fieldd4b.field10_2;

    this->fieldd4->frameTimer = this->fieldd4b.field04;
    this->fieldd4->animTime = this->fieldd4b.field08;

    this->fieldd4->fieldc0_4 = this->fieldd4b.field10_0;

    this->fieldd4->rot = this->fieldd4b.field12;
    this->fieldd4->scaleX = this->fieldd4b.field14;
    this->fieldd4->scaleY = this->fieldd4b.field18;
    this->fieldd4->ofsZ = this->fieldd4b.field1c;

    this->fieldd4->basePriorityW = this->fieldd4b.field20;
    this->fieldd4->fieldc0_0 = this->fieldd4b.field10_4;

    bool r0b = false;
    bool r1b = false;
    bool r2b = false;

    this->fieldd4->fieldc0_6 = 1;

    if (this->fieldd4->fieldc0_4 == 0 && this->fieldd4->rot == 0) {
        r2b = true;
    }
    if (r2b) {
        if (this->fieldd4->scaleX == 0x1000) {
            r1b = true;
        }
    }
    if (r1b) {
        if (this->fieldd4->scaleY == 0x1000) {
            r0b = true;
        }
    }
    this->fieldd4->fieldc0_7 = r0b;

    if (this->field246_5) {
        this->func_ov004_0209b5b8();
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209b5b8() {
    this->field230 = ((clField *)this->field)->func_0209b5b8_helper();

    UnkStruct_FF8 * r5 = this->fieldf8;
    u32 size = getResCharSize(0, 0, 1, r5->field04Res);
    VramHandle * handle = this->field->objCgVramMan->alloc(size, (u32)r5->field08, 2);
    this->field230->setup(0, 0, 1, handle, handle->offset, NULL, NULL, this->fieldf8->field04Res, this->fieldf8->field08, NULL, NULL);

    this->field230->ownsChar = 1;
    this->field230->state = 1;

    this->field230->func_ov003_0206a720(this->fieldd4->getAnim(), this->fieldd4->getFrame());
    this->field230->setPaused(1);

    this->field230->basePriorityW = 0;
    this->field230->priorityW = this->field230->basePriorityW;

    this->field230->alpha = 2;

    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWndOBJInsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3, FALSE);
    GX_SetVisibleWnd(GX_GetVisibleWnd() | GX_WNDMASK_OW);

    this->field246_5 = 1;
}

// MATCHED 100%
void clFieldChrPrim::func_ov004_0209b768() {
    this->field230->release();
    this->field246_5 = 0;
}

// MATCHED 100%
void clFieldChrPrim::func_ov003_0206b294() {
    this->clFieldChrBase::func_ov003_0206b294();

    this->func_ov004_02098f6c(NULL, &this->field170);
    this->func_ov004_0209a8c0(FALSE, &this->field1fc);
    this->func_ov004_0209a600(FALSE, &this->field1fc);
}

// MATCHED 100%
void clFieldChrPrim::func_ov003_0206b2ac() {
    this->clFieldChrBase::func_ov003_0206b2ac();

    if (this->field170.field00_0 != 0) {
        this->field170.field00_3 = 1;
    }

    if (this->field1fc.field00_2) {
        this->field1fc.field00_4 = 1;
    }

    if (this->field1fc.field00_0b != 0) {
        this->field1fc.field00_3 = 1;
    }
}

// MATCHED 100%
void clFieldChrPrim::func_ov003_0206b2bc() {
    this->clFieldChrBase::func_ov003_0206b2bc();

    if (this->field170.field00_0 != 0) {
        this->field170.field00_3 = 0;
    }

    if (this->field1fc.field00_2) {
        this->field1fc.field00_4 = 0;
    }

    if (this->field1fc.field00_0b != 0) {
        this->field1fc.field00_3 = 0;
    }
}
