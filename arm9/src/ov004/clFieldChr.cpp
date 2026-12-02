// objdiff-target: build/delinks/_dsd_gap@ov004_5.o

#include "globals.h"

#include "ov004/clFieldChr.h"
#include "ov004/clFieldChrPrim.h"

#include "main/heap.h"

#include "ov004/clField.h"

extern "C" {

#include <nitro.h>

#include "itcm/cpu_mem.h"

#include "main/rng.h"
#include "main/system.h"

#include "ov003/fieldMath.h"
#include "ov004/clFieldSystem.h"

// --- Extern Data Variables --- //

extern const u8 data_ov003_0207e50c[4];
extern const u8 data_ov003_0207e510[8];

extern const u8 data_ov004_0210c308[];

// --- Extern Functions --- //

void func_ov006_0212220c(MtxFx44 *, s32, s32, s32, s32);

// --- Variable Definitions --- //

const u8 triVtxEdgeBits[4] = { 5, 3, 6, 0 };  // 0x0210bfb4
const s8 hopShakeOfsX[4] = { 0, -1, 0, 1 };  // 0x0210bfc0
const u8 data_ov004_0210bfb8[4] = { 0, 0, 1, 1 };  // 0x0210bfb8
const u8 quadVtxEdgeBits[4] = { 9, 3, 6, 12 };  // 0x0210bfbc
const u8 shadowAnimBySize[8] = { 0, 0, 3, 6, 7, 8, 9, 0 };  // 0x0210bfc4
const u8 cornerMaskToBoxEdges[16] = { 0, 3, 6, 7, 12, 15, 14, 15, 9, 11, 15, 15, 13, 15, 15, 15 };  // 0x0210bfcc
const s8 defaultFlickerDurations[0x1a] = {  // 0x0210bfdc
    -1,
    4, 8, 4, 8, 4, 6, 4, 6,
    4, 4, 4, 4, 4, 4, 4, 4,
    2, 2, 2, 2, 2, 2, 2, 2,
    -1,
};
const s8 moveDirCorners[9][4] = {  // 0x0210bff8
    { 0, 3, -1, -1 },
    { 3, 0, 2, -1 },
    { 3, 2, -1, -1 },
    { 2, 1, 3, -1 },
    { 1, 2, -1, -1 },
    { 1, 2, 0, -1 },
    { 0, 1, -1, -1 },
    { 0, 3, 1, -1 },
    { 0, 1, 2, 3 },
};

// --- Function Declarations --- //

s32 classifyPointInPoly(FieldMapPoly *, fx32, fx32, s32);  // 0x020a91b0
fx32 getPolyHeightAt(FieldMapPoly *, fx32, fx32, BOOL);  // 0x020a9594

fx32 getPolyBottom(FieldMapPoly *);  // 0x020a958c

}

// --- Function Definitions --- //

// MATCHED 100%
clFieldChrPrim::clFieldChrPrim(clFieldBase * field, u8 id, UnkStruct_0206b0f4 * spawn, u32 param4) : clGuideMapChr(field, id, spawn, param4) {
    this->move.axes = 0;
    this->orbit.active = 0;
    this->tween.active = 0;

    this->screenX = this->screenY = 0;
    this->drawOfsX = this->drawOfsY = 0;

    this->moveState = this->field22c = 0;

    this->velX = this->velY = 0;

    this->animeMode = ANIME_MODE_3;

    this->flickerMode = FLICKER_OFF;

    this->cellAnime = 0;

    this->field112 = this->field114 = this->field116 = this->field11a = -1;

    this->field244 = 0;

    this->field14e_12 = 0;

    this->defaultMoveSpeed = 0x2000;
    this->defaultMoveAccel = 0;
    this->defaultMoveMaxSpeed = 0x2000;
    this->defaultMoveDecel = -0x2000;

    this->resetMoveParams();

    this->skipUpdate = 0;

    if (spawn == NULL) {
        return;
    }

    this->posX = this->prevX = spawn->x << FX32_SHIFT;
    this->posY = this->prevY = spawn->y << FX32_SHIFT;

    this->field110 = spawn->field08_1;
    this->field118 = spawn->field08_8;

    this->prevFacing = (spawn->field06 & 0x8000) ? (spawn->field06 & ~0x8000) : 0;
    this->facing = this->prevFacing;
    this->visible = spawn->field10_0 & param4;

    this->field246_0 = !spawn->field10_19;
}

// MATCHED 100%
clFieldChrPrim::~clFieldChrPrim() {}

// MATCHED 100%
void clFieldChrPrim::createCellAnime() {
    this->cellAnime = new(this->field->unk_virtual_13(), NULL, FALSE) clFieldCellAnime;

    this->cellAnime->baseSpeed = this->getDefaultAnimeSpeed();
    this->cellAnime->ofsZ_0 = this->id;

    this->cellAnime->charHandle = NULL;
}

// MATCHED 100%
s16 clFieldChrPrim::getDefaultAnimeSpeed() {
    return 0x100;
}

// MATCHED 100%
void clFieldChrPrim::recreateCellAnime() {
    this->clFieldChrPrim::createCellAnime();
}

// MATCHED 100%
void clFieldChrPrim::initCellAnime(UnkStruct_FF8 * charRes, UnkStruct_FFC * plttRes, u32 param3, s16 speed) {
    if (charRes->field2d_0) {
        charRes = charRes->field04;
    }

    if (plttRes->field10_0) {
        plttRes = plttRes->field04;
    }

    u16 * pafData = charRes->field00->field08_5 ? plttRes->field08 : NULL;

    this->cellAnime->initAlloc(this->field->unk_virtual_05(), (param3 == 0), this->field->unk_virtual_06(), this->field->unk_virtual_07(), charRes->field04Res, charRes->field08, plttRes->field04Raw, pafData);

    clFieldCellAnime * anime;
    u16 visible = this->visible;

    anime = this->cellAnime;
    if (!anime->visible && visible == 1) {
        anime->loadedCell = -1;
    }

    anime->visible = visible;

    s16 animeSpeed = speed;
    if (animeSpeed == 0) {
        animeSpeed = this->getDefaultAnimeSpeed();
    }

    anime = this->cellAnime;
    anime->baseSpeed = animeSpeed;
    anime->speed = anime->baseSpeed;

    this->fieldf8 = charRes;
    this->fieldfc = plttRes;

    this->updateBounds();
}

// MATCHED 100%
void clFieldChrPrim::changeCellAnime(UnkStruct_FF8 * charRes, UnkStruct_FFC * plttRes, s32 anim, BOOL updateBounds, s16 speed) {
    clFieldCellAnime * anime = this->cellAnime;

    if (anime != NULL && anime->state != 0) {
        if (charRes->field2d_0) {
            charRes = charRes->field04;
        }
        if (plttRes->field10_0) {
            plttRes = plttRes->field04;
        }

        anime->release();

        this->field->unk_virtual_06()->compact(2);

        if (anim < 0) {
            anim = this->cellAnime->getAnim();
        }

        this->cellAnime->initAlloc(this->field->unk_virtual_05(), 1, this->field->unk_virtual_06(), this->field->unk_virtual_07(), charRes->field04Res, charRes->field08, plttRes->field04Raw, (charRes->field00->field08_5) ? plttRes->field08 : NULL);
        this->cellAnime->func_ov003_0206a720(anim, -1);

        this->setAnimeSpeed(speed);

        this->cellAnime->priorityW = this->cellAnime->basePriorityW;

        this->fieldf8 = charRes;
        this->fieldfc = plttRes;

        if (updateBounds) {
            this->updateBounds();
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::setAnimeSpeed(s16 speed) {
    if (speed == 0) {
        speed = this->cellAnime->baseSpeed;
    }

    clFieldCellAnime * anime = this->cellAnime;
    anime->baseSpeed = speed;
    anime->speed = anime->baseSpeed;
}

// MATCHED 100%
void clFieldChrPrim::unloadCellAnime() {
    if (this->cellAnime != NULL && this->cellAnime->state != 0) {
        this->fieldf8 = NULL;
        this->cellAnime->release();
    }
}

// MATCHED 100%
void clFieldChrPrim::playAnime(s32 anim, s32 frame, u32 resetLoop, BOOL updateBounds) {
    if (resetLoop != 0) {
        clFieldCellAnime * anime = this->cellAnime;
        anime->endMode = 0;
        anime->playCount = -1;
        anime->ended = 0;
    }

    this->cellAnime->func_ov003_0206a720(anim, frame);

    if (updateBounds) {
        this->updateBounds();
    }
}

// MATCHED 100%
void clFieldChrPrim::updateCulling() {
    if (this->active) {
        this->prevOffScreen = this->offScreen;

        if (this->isOffScreen()) {
            this->offScreen = 1;

            if (this->visible && this->flickerMode == FLICKER_OFF && this->fieldd3_2 == 0) {
                this->cellAnime->visible = 0;
            }
        } else {
            this->offScreen = 0;

            if (this->visible && this->flickerMode == FLICKER_OFF && this->fieldd3_2 == 0) {
                clFieldCellAnime * anime = this->cellAnime;
                if (anime->visible == 0) {
                    anime->loadedCell = -1;
                }
                anime->visible = 1;
            }
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::isOffScreen() {
    BOOL result = TRUE;
    BOOL outY = TRUE;
    BOOL outX = TRUE;

    if (this->screenX + (this->boundsLeft >> FX32_SHIFT) < 0x100) {
        if (this->screenX + (this->boundsRight >> FX32_SHIFT) >= 0) {
            outX = FALSE;
        }
    }

    if (outX == FALSE) {
        if (this->screenY + ((this->boundsTop - this->boundsHeight) >> FX32_SHIFT) < 0xc0) {
            outY = FALSE;
        }
    }

    if (outY == FALSE) {
        if (this->screenY + (this->boundsBottom >> FX32_SHIFT) + 4 >= 0) {
            result = FALSE;
        }
    }

    return result;
}

// MATCHED 100%
BOOL clFieldChrPrim::isTouched() {
    fx32 bottom = this->boundsBottom;

    BOOL result = FALSE;
    BOOL inTop = FALSE;
    BOOL inX = FALSE;

    if (systemState.touchpad.x >= this->screenX + (this->boundsLeft >> FX32_SHIFT)
        && systemState.touchpad.x <= this->screenX + (this->boundsRight >> FX32_SHIFT)) {
            inX = TRUE;
    }

    if (inX) {
        if (systemState.touchpad.y >= this->screenY + ((this->boundsTop - this->boundsHeight) >> FX32_SHIFT)) {
            inTop = TRUE;
        }
    }

    if (inTop) {
        if (systemState.touchpad.y <= this->screenY + (bottom >> FX32_SHIFT)) {
            result = TRUE;
        }
    }

    return result;
}

// MATCHED 100%
void clFieldChrPrim::selectAnime() {
    clFieldCellAnime * anime = this->cellAnime;
    if (anime->state != 0) {
        u32 action = ACTION_NONE;

        switch (this->animeMode) {
            case ANIME_MODE_0: {
                if (anime->playCount <= 0) {
                    action = ACTION_6;
                }
                break;
            }
            case ANIME_MODE_4: {
                action = ACTION_2;
            }
            case ANIME_MODE_1: {
                if (this->fieldf8->field00->field08_3) {
                    u8 dirCount = data_ov003_0207e50c[this->fieldf8->field00->field08_1];
                    if (dirCount < (u32)anime->getAnim() && (u32)this->cellAnime->getAnim() < dirCount * 2) {
                        action = ACTION_2;
                    }
                }

                clFieldCellAnime * anime2 = this->cellAnime;
                if (anime2->playCount == 0 && this->moveState != MOVE_STATE_IDLE) {
                    anime2->endMode = 0;
                    anime2->playCount = -1;
                    anime2->ended = 0;
                }

                break;
            }
            case ANIME_MODE_2:
            case ANIME_MODE_3: {
                if (this->moveState == MOVE_STATE_MOVING) {
                    action = (this->prevMoveState == MOVE_STATE_IDLE) ? ACTION_1 : ACTION_2;
                } else if (this->moveState == MOVE_STATE_IDLE) {
                    if (anime->playCount <= 0) {
                        action = ACTION_3;
                    }
                }

                break;
            }
            case ANIME_MODE_5: {
                if (this->moveState == MOVE_STATE_MOVING) {
                    action = (this->prevMoveState == MOVE_STATE_IDLE) ? ACTION_1 : ACTION_2;
                } else if (anime->playCount <= 0) {
                    action = ACTION_3;
                }
            }
        }

        this->cellAnime->speed = this->cellAnime->baseSpeed;

        this->playAction(action, 1);
    }
}

// MATCHED 100%
void clFieldChrPrim::playAction(u32 action, BOOL updateBounds) {
    s32 anim = this->cellAnime->getAnim();
    s32 frame = -1;
    bool paused = false;

    if (action == ACTION_6) {
        paused = true;
    } else if (action != ACTION_NONE) {
        FieldAnimeRes * res = this->fieldf8->field00;

        if (res->field08_1 == 0) {
            if (action == ACTION_3) {
                frame = 0;
                paused = true;
            }
        } else {
            u8 dirCount = data_ov003_0207e50c[res->field08_1];
            anim = (res->field08_1 == 2) ? this->facing : data_ov003_0207e510[this->facing];

            switch (action) {
                case ACTION_3: {
                    if (res->field08_3) {
                        anim += dirCount;
                    } else {
                        frame = 0;
                        paused = true;
                    }
                    break;
                }
                case ACTION_5: {
                    if (res->field08_4) {
                        anim += dirCount;
                    }
                }
                case ACTION_4: {
                    if (res->field08_4) {
                        anim += dirCount;
                    }

                    if (res->field08_3) {
                        anim += dirCount;
                    }

                    if (anim != this->cellAnime->getAnim()) {
                        paused = true;
                    }
                    break;
                }
                case ACTION_1: {
                    frame = 1;
                }
            }
        }

        if (anim != this->cellAnime->getAnim()) {
            this->playAnime(anim, frame, 0, updateBounds);
        }
    }

    this->cellAnime->setPaused(paused);
}

// MATCHED 100%
void clFieldChrPrim::calcScreenPos() {
    if (this->active || this->visible) {
        this->screenX = this->posX >> FX32_SHIFT;
        this->screenY = this->posY >> FX32_SHIFT;
    }
}

// MATCHED 100%
void clFieldChrPrim::updateXform() {
    if (this->canDraw()) {
        this->field246_7 = 0;

        this->cellAnime->ofsX = (this->screenX + this->drawOfsX) << FX32_SHIFT;
        this->cellAnime->ofsY = (this->screenY + this->drawOfsY) << FX32_SHIFT;
        this->cellAnime->updateXform();

        if (this->hasWindowAnime) {
            this->windowAnime->copyState(this->cellAnime);
            this->windowAnime->updateXform();
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::canDraw() {
    if (this->visible == 0 || this->cellAnime->state == 0) {
        if (this->cellAnime != NULL && this->cellAnime->fieldc0_6 == 3) {
            this->cellAnime->mtxDirty = 0;
        }

        return FALSE;
    }

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::update() {
    if (this->skipUpdate == 0) {
        this->updateFlicker();

        if (this->active) {
            this->stepMove(&this->move);
            this->stepOrbit(&this->orbit);

            this->posX += this->velX;
            this->posY += this->velY;

            this->checkMoveEnd(&this->move);
            this->checkOrbitEnd(&this->orbit);
        }

        if (this->visible) {
            this->stepTween(&this->tween);
            this->checkTweenEnd(&this->tween);
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::postUpdate() {
    this->updateMoveState();
}

// MATCHED 100%
void clFieldChrPrim::updateBounds() {
    if (this->fieldf8->field0c == NULL) {
        this->setDefaultBounds();
    } else {
        u32 anim;
        if (this->cellAnime->getAnim() >= this->fieldf8->animCount) {
            anim = 0;
        } else {
            anim = this->cellAnime->getAnim();
        }

        UnkStruct_FF8_18 * box = &this->fieldf8->boundsBoxes[this->fieldf8->animBoxes[anim].bounds];
        s32 x = box->x;
        s32 y = box->y;
        u8 height = box->height;
        u8 depth = box->depth;
        u8 width = box->width;

        this->boundsLeft = x << FX32_SHIFT;
        this->boundsRight = this->boundsLeft + (width << FX32_SHIFT);
        this->boundsBottom = y << FX32_SHIFT;
        this->boundsTop = this->boundsBottom + (-depth << FX32_SHIFT);
        this->boundsHeight = height << FX32_SHIFT;
    }
}

// MATCHED 100%
void clFieldChrPrim::setBasePriority(u8 prio0, u8 prio1, u8 prio2, s8 prio3) {
    this->cellAnime->basePriority[0] = prio0;
    this->cellAnime->basePriority[1] = prio1;
    this->cellAnime->basePriority[2] = prio2;
    this->cellAnime->basePriority[3] = prio3;
}

// MATCHED 100%
void clFieldChrPrim::updateMoveState() {
    this->moveState = (this->velX != 0 || this->velY != 0);
    this->field22c = data_ov004_0210bfb8[this->moveState];
}

// MATCHED 100%
void clFieldChrPrim::savePrevState() {
    this->prevX = this->posX;
    this->prevY = this->posY;

    this->prevScreenX = this->screenX;
    this->prevScreenY = this->screenY;
    this->prevDrawOfsX = this->drawOfsX;
    this->prevDrawOfsY = this->drawOfsY;

    this->prevMoveState = this->moveState;

    this->prevFacing = this->facing;

    this->field22e = this->field22c;

    this->velX = this->velY = 0;
}

// MATCHED 100%
void clFieldChrPrim::setFacing(u32 dir, BOOL updateAnime) {
    this->facing = dir;

    if (this->animeMode >= ANIME_MODE_3) {
        this->angle = (this->facing * 2) << FX32_SHIFT;
    }

    if (updateAnime) {
        this->selectAnime();
    }
}

// MATCHED 100%
clFieldChrPrim * clFieldChrPrim::findOverlappingChr() {
    clFieldCellAnime * anime = this->cellAnime;
    if (anime != NULL && anime->state != 0) {
        fx32 left = anime->ofsX + this->boundsLeft;
        fx32 right = anime->ofsX + this->boundsRight;
        fx32 bottom = anime->ofsY + this->boundsBottom;
        fx32 top = anime->ofsY + this->boundsTop - this->boundsHeight;

        clFieldChrBase ** it = this->field->field20;
        s32 count = this->field->fieldd1;
        while (count != 0) {
            clFieldChrPrim * other = (clFieldChrPrim *)(*it);

            if (this->id != other->id && other->active && other->fieldd3_2 == 0 && other->getChrType() != 10) {
                other = (clFieldChrPrim *)(*it);

                if (other->visible && this->cellAnime->state != 0 
                    && left < other->cellAnime->ofsX + other->boundsRight 
                    && right > other->cellAnime->ofsX + other->boundsLeft 
                    && top < other->cellAnime->ofsY + other->boundsBottom 
                    && bottom > other->cellAnime->ofsY + other->boundsTop - other->boundsHeight) {
                    return other;
                }
            }

            count--;
            it++;
        }
    }

    return NULL;
}

// MATCHED 100%
void clFieldChrPrim::setAnimeMode(u32 mode) {
    this->animeMode = mode;

    if (mode >= ANIME_MODE_3) {
        this->angle = (this->facing * 2) << FX32_SHIFT;

        if (mode == ANIME_MODE_3) {
            this->cellAnime->func_ov003_0206a720(this->cellAnime->getAnim(), 0);
        }
    }

    clFieldCellAnime * anime = this->cellAnime;
    anime->endMode = 0;
    anime->playCount = -1;
    anime->ended = 0;

    this->cellAnime->setPaused(0);
}

// MATCHED 100%
void clFieldChrPrim::setPos(fx32 x, fx32 y) {
    this->prevX = x;
    this->posX = x;

    this->prevY = y;
    this->posY = y;
}

// MATCHED 100%
void clFieldChrPrim::resetMoveParams() {
    this->moveSpeed = this->defaultMoveSpeed;
    this->moveAccel = this->defaultMoveAccel;
    this->moveMaxSpeed = this->defaultMoveMaxSpeed;
    this->moveDecel = this->defaultMoveDecel;

    this->field148 = 0;
}

// MATCHED 100%
void clFieldChrPrim::setMoveParams(fx32 speed, fx32 accel, fx32 maxSpeed, fx32 decel) {
    if (speed != -1) {
        this->moveSpeed = speed;
    }
    if (accel != -1) {
        this->moveAccel = accel;
    }
    if (maxSpeed != -1) {
        this->moveMaxSpeed = maxSpeed;
    }
    if (decel != -1) {
        this->moveDecel = decel;
    }

    this->field148 = 0;
}

// MATCHED 100%
void clFieldChrPrim::addVelocity(fx32 dx, fx32 dy) {
    this->velX += dx;
    this->velY += dy;

    if (this->velX != 0 || this->velY != 0) {
        this->angle = FX_Atan2Idx(this->velY, this->velX) + 0x4000;

        if (this->animeMode > ANIME_MODE_2 && (dx != 0 || dy != 0)) {
            this->facing = ((this->angle + 0x1000) / 0x2000) & 7;
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::startMove(u32 relative, fx32 x, fx32 y, fx32 speed, fx32 accel, fx32 maxSpeed, fx32 decel, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    fx32 dx;
    fx32 dy;
    if (relative == 1) {
        dx = x;
        dy = y;
        x += this->posX;
        y += this->posY;
    } else {
        dx = x - this->posX;
        dy = y - this->posY;
    }

    move->axes = 0;
    move->axisX = (dx != 0);
    move->axisY = (dy != 0);

    if ((move->axes & 3) == 0) {
        return FALSE;
    }

    move->paused = 0;
    move->timed = 0;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = 0;
    move->stopOnMapContact = 0;

    move->startX = this->posX;
    move->startY = this->posY;
    move->targetX = x;
    move->targetY = y;
    move->targetChr = NULL;

    move->angle = FX_Atan2Idx(dy, dx) + 0x4000;
    move->frame = 0;

    if (speed != 0) {
        move->speed = speed;
        move->accel = accel;
        move->maxSpeed = maxSpeed;
        move->decel = decel;
    } else {
        speed = this->moveSpeed;

        move->speed = speed;
        move->accel = this->moveAccel;
        move->maxSpeed = this->moveMaxSpeed;
        move->decel = this->moveDecel;
    }

    clampVecLength2D(dx, dy, speed, &move->stepX, &move->stepY);

    if (move->stepX == 0) {
        move->stepX = dx;
    }
    if (move->stepY == 0) {
        move->stepY = dy;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startMoveToChr(clGuideMapChr * target, fx32 ofsX, fx32 ofsY, fx32 speed, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    move->axes = 0;
    move->axisX = (this->posX != target->posX + ofsX);
    move->axisY = (this->posY != target->posY + ofsY);

    if ((move->axes & 3) == 0) {
        return FALSE;
    }

    move->paused = 0;
    move->timed = 0;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = 0;
    move->stopOnMapContact = 0;

    move->startX = this->posX;
    move->startY = this->posY;

    move->targetX = ofsX;
    move->targetY = ofsY;
    move->targetChr = target;

    move->frame = 0;

    if (speed != 0) {
        move->maxSpeed = speed;
        move->speed = speed;
        move->decel = 0;
        move->accel = 0;
    } else {
        move->speed = this->moveSpeed;
        move->accel = this->moveAccel;
        move->maxSpeed = this->moveMaxSpeed;
        move->decel = this->moveDecel;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startMoveTimed(u32 relative, s32 x, s32 y, s32 frames, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    fx32 dx;
    fx32 dy;
    if (relative == 1) {
        dx = x;
        dy = y;
        x += this->posX;
        y += this->posY;
    } else {
        dx = x - this->posX;
        dy = y - this->posY;
    }

    move->axes = 3;
    move->paused = 0;
    move->timed = 1;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = 0;
    move->stopOnMapContact = 0;

    move->startX = this->posX;
    move->startY = this->posY;

    move->targetX = x;
    move->targetY = y;

    move->targetChr = NULL;

    move->angle = FX_Atan2Idx(dy, dx) + 0x4000;
    move->frame = 0;

    move->frames = frames;

    move->stepX = dx / frames;
    move->stepY = dy / frames;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startMoveToChrTimed(clGuideMapChr * target, fx32 ofsX, fx32 ofsY, s32 frames, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    move->axes = 3;
    move->paused = 0;
    move->timed = 1;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = 0;
    move->stopOnMapContact = 0;

    move->startX = this->posX;
    move->startY = this->posY;

    move->targetX = ofsX;
    move->targetY = ofsY;

    move->targetChr = target;

    move->frame = 0;

    move->frames = frames;

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::endMove(BOOL snap, FieldChrMove * move) {
    if (move->axes) {
        move->axes = 0;

        if (snap) {
            if (move->targetChr != NULL) {
                this->posX = move->targetChr->posX + move->targetX;
                this->posY = move->targetChr->posY + move->targetY;
            } else {
                this->posX = move->targetX;
                this->posY = move->targetY;
            }
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::stepMove(FieldChrMove * move) {
    FieldChrMove tmpMove;
    fx32 ofsY;
    fx32 ofsX;
    fx32 chrY;
    fx32 chrX;

    if (move->axes != 0 && move->paused == 0) {
        if (move->targetChr != NULL) {
            tmpMove.axes = 0;

            chrX = move->targetChr->posX;
            ofsX = move->targetX;
            chrY = move->targetChr->posY;
            ofsY = move->targetY;

            if (move->timed == 0) {
                this->startMove(0, chrX + ofsX, chrY + ofsY, move->speed, move->accel, move->maxSpeed, move->decel, move->stopAtTarget, move->useVelocity, &tmpMove);
            } else {
                s32 framesLeft = move->frames - move->frame;
                if (framesLeft <= 0) {
                    framesLeft = 1;
                }

                this->startMoveTimed(0, chrX + ofsX, chrY + ofsY, framesLeft, move->stopAtTarget, move->useVelocity, &tmpMove);
            }

            this->stepMove(&tmpMove);
        } else {
            if (move->timed == 0 && move->braking != 0) {
                move->speed += move->decel;
                if (move->speed < -move->decel) {
                    move->speed = -move->decel;
                }
                clampVecLength2D(move->targetX - this->posX, move->targetY - this->posY, move->speed, &move->stepX, &move->stepY);
            }

            if (move->useVelocity) {
                this->addVelocity(move->stepX, move->stepY);
            } else {
                this->posX += move->stepX;
                this->posY += move->stepY;
            }

            if (move->timed == 0 && move->braking == 0 && move->accel > 0 && move->speed < move->maxSpeed) {
                move->speed += move->accel;
                if (move->speed > move->maxSpeed) {
                    move->speed = move->maxSpeed;
                }
                clampVecLength2D(move->targetX - this->posX, move->targetY - this->posY, move->speed, &move->stepX, &move->stepY);
            }
        }

        move->frame++;
    }
}

// MATCHED 100%
void clFieldChrPrim::checkMoveEnd(FieldChrMove * move) {
    if (move->axes != 0 && move->stopAtTarget && move->paused == 0) {
        if (move->targetChr != NULL) {
            if (move->timed == 0) {
                fx32 targetX = move->targetChr->posX + move->targetX;
                if ((targetX <= this->prevX && targetX > this->posX) || (targetX >= this->prevX && targetX < this->posX)) {
                    this->posX = targetX;
                }

                fx32 targetY = move->targetChr->posY + move->targetY;
                if ((targetY <= this->prevY && targetY > this->posY) || (targetY >= this->prevY && targetY < this->posY)) {
                    this->posY = targetY;
                }

                move->axes = (this->posX != targetX || this->posY != targetY);
            } else if (move->frame >= move->frames) {
                this->posX = move->targetChr->posX + move->targetX;
                this->posY = move->targetChr->posY + move->targetY;
                move->axes = 0;
            }
        } else if (move->timed == 0) {
            if (move->axisX) {
                fx32 targetX = move->targetX;
                if ((move->startX > targetX && this->posX <= targetX) || (move->startX < targetX && this->posX >= targetX)) {
                    this->posX = targetX;
                    move->axisX = 0;
                }
            }

            if (move->axisY) {
                fx32 targetY = move->targetY;
                if ((move->startY > targetY && this->posY <= targetY) || (move->startY < targetY && this->posY >= targetY)) {
                    this->posY = targetY;
                    move->axisY = 0;
                }
            }

            if (move->axes != 0 && move->decel < 0) {
                s32 v;
                s32 speed = move->speed;
                s32 stopDist = 0;

                v = speed;
                do {
                    v -= speed;
                    stopDist += v;
                } while (v > 0);

                fx32 dy = move->targetY - this->posY;
                fx32 dx = move->targetX - this->posX;
                move->braking = (stopDist >= FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy)));
            }
        } else if (move->frame >= move->frames) {
            this->posX = move->targetX;
            this->posY = move->targetY;
            move->axes = 0;
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::startOrbit(u32 relative, fx32 centerX, fx32 centerY, u32 relativeAngle, s32 angle, fx32 speed, fx32 accel, fx32 maxSpeed, fx32 decel, s32 dir, fx32 squash, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    if (relative == 1) {
        centerX += this->posX;
        centerY += this->posY;
    }

    s32 startAngle = (u16)(FX_Atan2Idx(this->posY - centerY, this->posX - centerX) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        sweep = angle;
        endAngle = angle * dir + startAngle;
    } else {
        endAngle = (u16)angle;
        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    if ((this->posX == centerX && this->posY == centerY) || sweep == 0) {
        return FALSE;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 0;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;
    orbit->centerChr = NULL;
    orbit->frame = 0;
    orbit->dir = dir;
    orbit->useVelocity = useVelocity;
    orbit->centerX = centerX;
    orbit->centerY = centerY;
    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;
    orbit->remaining = sweep;
    orbit->squash = squash;

    fx32 dist = vecLength2D(this->posX - centerX, this->posY - centerY);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    fx32 radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusX = radiusX;
    orbit->radiusY = FX_Mul(radiusX, squash);
    orbit->circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);

    if (speed != 0) {
        orbit->speed = speed;
        orbit->accel = accel;
        orbit->maxSpeed = maxSpeed;
        orbit->decel = decel;
    } else {
        orbit->speed = this->moveSpeed;
        orbit->accel = this->moveAccel;
        orbit->maxSpeed = this->moveMaxSpeed;
        orbit->decel = this->moveDecel;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startOrbitChr(clGuideMapChr * center, fx32 ofsX, fx32 ofsY, u32 relativeAngle, s32 angle, s32 speed, s32 dir, fx32 squash, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    s32 startAngle = (u16)(FX_Atan2Idx(this->posY - center->posY, this->posX - center->posX) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        sweep = angle;
        endAngle = angle * dir + startAngle;
    } else {
        endAngle = (u16)angle;
        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 0;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;
    orbit->centerChr = center;
    orbit->frame = 0;
    orbit->dir = dir;
    orbit->useVelocity = useVelocity;
    orbit->centerX = ofsX;
    orbit->centerY = ofsY;
    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;
    orbit->remaining = sweep;
    orbit->squash = squash;
    orbit->speed = orbit->maxSpeed = speed;
    orbit->accel = orbit->decel = 0;

    fx32 dist = vecLength2D(this->posX - center->posX, this->posY - center->posY);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    fx32 radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusX = radiusX;
    orbit->radiusY = FX_Mul(radiusX, squash);
    orbit->circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startOrbitTimed(u32 relative, fx32 centerX, fx32 centerY, u32 relativeAngle, s32 angle, s32 frames, s32 dir, fx32 squash, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    if (relative == 1) {
        centerX += this->posX;
        centerY += this->posY;
    }

    s32 startAngle = (u16)(FX_Atan2Idx(this->posY - centerY, this->posX - centerX) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        sweep = angle;
        endAngle = angle * dir + startAngle;
    } else {
        endAngle = (u16)angle;
        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 1;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;
    orbit->centerChr = NULL;
    orbit->frame = 0;
    orbit->dir = dir;
    orbit->useVelocity = useVelocity;
    orbit->centerX = centerX;
    orbit->centerY = centerY;
    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;
    orbit->remaining = sweep;
    orbit->frames = frames;
    orbit->squash = squash;

    fx32 dist = vecLength2D(this->posX - centerX, this->posY - centerY);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    fx32 radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusX = radiusX;
    orbit->radiusY = FX_Mul(radiusX, squash);

    fx32 circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);
    orbit->circumference = circumference;
    orbit->speed = FX_Mul(circumference, sweep) / (frames * 16);

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startOrbitChrTimed(clGuideMapChr * center, fx32 ofsX, fx32 ofsY, u32 relativeAngle, s32 angle, s32 frames, s32 dir, fx32 squash, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    s32 startAngle = (u16)(FX_Atan2Idx(this->posY - center->posY, this->posX - center->posX) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        sweep = angle;
        endAngle = angle * dir + startAngle;
    } else {
        endAngle = (u16)angle;
        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 1;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;
    orbit->centerChr = center;
    orbit->frame = 0;
    orbit->dir = dir;
    orbit->useVelocity = useVelocity;
    orbit->centerX = ofsX;
    orbit->centerY = ofsY;
    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;
    orbit->remaining = sweep;
    orbit->frames = frames;
    orbit->squash = squash;

    fx32 dist = vecLength2D(this->posX - center->posX, this->posY - center->posY);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    fx32 radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusX = radiusX;
    orbit->radiusY = FX_Mul(radiusX, squash);

    fx32 circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);
    orbit->circumference = circumference;
    orbit->speed = FX_Mul(circumference, sweep) / (frames * 16);

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::endOrbit(BOOL snap, FieldChrOrbit * orbit) {
    if (orbit->active) {
        orbit->active = 0;

        if (snap) {
            orbit->angle = orbit->endAngle;

            this->calcOrbitPos(&this->posX, &this->posY, orbit);
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::stepOrbit(FieldChrOrbit * orbit) {
    if (orbit->active && !orbit->paused) {
        if (!orbit->timed && orbit->braking) {
            orbit->speed += orbit->decel;
            if (orbit->speed < -orbit->decel) {
                orbit->speed = -orbit->decel;
            }
        }

        fx32 angleStep = FX_Div(0x10000, FX_Div(orbit->circumference, orbit->speed));
        orbit->angle += angleStep * orbit->dir;
        orbit->remaining -= angleStep;

        fx32 x;
        fx32 y;
        this->calcOrbitPos(&x, &y, orbit);

        if (orbit->useVelocity) {
            this->addVelocity(x - this->posX, y - this->posY);
        } else {
            this->posX = x;
            this->posY = y;
        }

        if (!orbit->timed && !orbit->braking && orbit->accel > 0 && orbit->speed < orbit->maxSpeed) {
            orbit->speed += orbit->accel;
            if (orbit->speed > orbit->maxSpeed) {
                orbit->speed = orbit->maxSpeed;
            }
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::checkOrbitEnd(FieldChrOrbit * orbit) {
    if (orbit->active && !orbit->paused) {
        if (orbit->stopAtTarget) {
            if (!orbit->timed) {
                if (orbit->remaining <= 0) {
                    orbit->angle = orbit->endAngle;

                    this->calcOrbitPos(&this->posX, &this->posY, orbit);
                    orbit->active = 0;
                } else if (orbit->decel < 0) {
                    s32 v = orbit->speed;
                    s32 stopDist = 0;
                    do {
                        v += orbit->decel;
                        stopDist += v;
                    } while (v > 0);

                    orbit->braking = (FX_Div(0x10000, FX_Div(orbit->circumference, stopDist)) >= orbit->remaining);
                }
            } else if (orbit->frame == orbit->frames) {
                orbit->angle = orbit->endAngle;

                this->calcOrbitPos(&this->posX, &this->posY, orbit);
                orbit->active = 0;
            }
        }

        orbit->frame++;
    }
}

// MATCHED 100%
void clFieldChrPrim::calcOrbitPos(fx32 * outX, fx32 * outY, FieldChrOrbit * orbit) {
    *outX = FX_Mul(orbit->radiusX, FX_CosIdx((u16)(orbit->angle - 0x4000)));
    *outY = FX_Mul(FX_Mul(orbit->radiusX, FX_SinIdx((u16)(orbit->angle - 0x4000))), orbit->squash);

    if (orbit->centerChr != NULL) {
        *outX += orbit->centerChr->posX;
        *outY += orbit->centerChr->posY;
    } else {
        *outX += orbit->centerX;
        *outY += orbit->centerY;
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::readPadDir(BOOL useButtons, fx32 * outX, fx32 * outY) {
    u16 dir = systemState.inputState.hold;
    u16 pressed = systemState.inputState.press;

    if (useButtons) {
        if (dir & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            if (pressed & PAD_BUTTON_A) {
                dir &= ~PAD_BUTTON_Y; 
            } else if (pressed & PAD_BUTTON_Y) {
                dir &= ~PAD_BUTTON_A;
            }

            if (pressed & PAD_BUTTON_B) {
                dir &= ~PAD_BUTTON_X;
            } else if (pressed & PAD_BUTTON_X) {
                dir &= ~PAD_BUTTON_B;
            }

            if ((dir & (PAD_BUTTON_A | PAD_BUTTON_Y)) == (PAD_BUTTON_A | PAD_BUTTON_Y)) {
                if (this->prevX > this->posX) {
                    dir &= ~PAD_BUTTON_A;
                } else {
                    dir &= ~PAD_BUTTON_Y;
                }
            }

            if ((dir & (PAD_BUTTON_B | PAD_BUTTON_X)) == (PAD_BUTTON_B | PAD_BUTTON_X)) {
                if (this->prevY > this->posY) {
                    dir &= ~PAD_BUTTON_B;
                } else {
                    dir &= ~PAD_BUTTON_X;
                }
            }

            switch (dir & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
                case PAD_BUTTON_X:
                    dir = 0;
                    break;
                case PAD_BUTTON_X | PAD_BUTTON_A:
                    dir = 1;
                    break;
                case PAD_BUTTON_A:
                    dir = 2;
                    break;
                case PAD_BUTTON_A | PAD_BUTTON_B:
                    dir = 3;
                    break;
                case PAD_BUTTON_B:
                    dir = 4;
                    break;
                case PAD_BUTTON_B | PAD_BUTTON_Y:
                    dir = 5;
                    break;
                case PAD_BUTTON_Y:
                    dir = 6;
                    break;
                case PAD_BUTTON_X | PAD_BUTTON_Y:
                    dir = 7;
                    break;
                default:
                    dir = 0xff;
                    break;
            }
        } else {
            dir = 0xff;
        }
    } else {
        dir = (dir & 0xf0) >> 4;
        dir = data_ov004_0210c308[dir];
    }

    if (dir == 0xff) {
        return FALSE;
    }

    dir8ToVec(dir, this->moveSpeed, outX, outY);

    this->addVelocity(*outX, *outY);

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::moveByPad(BOOL useButtons) {
    fx32 dx, dy;
    if (this->readPadDir(useButtons, &dx, &dy)) {
        this->startMoveTimed(1, dx, dy, 1, 1, 1, &this->move);
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::startScale(u32 relative, s16 scaleX, s16 scaleY, s32 stepX, s32 stepY, FieldChrTween * tween) {
    if (relative == 1) {
        clFieldCellAnime * anime = this->cellAnime;
        scaleX += anime->scaleX;
        scaleY += anime->scaleY;
    }

    tween->scaleX = (scaleX != this->cellAnime->scaleX);
    tween->scaleY = (scaleY != this->cellAnime->scaleY);
    if (tween->scaleAxes == 0) {
        return FALSE;
    }

    tween->scalePaused = 0;
    tween->scaleTimed = 0;
    tween->scaleFrame = 0;
    tween->startScaleX = this->cellAnime->scaleX;
    tween->startScaleY = this->cellAnime->scaleY;
    tween->targetScaleX = scaleX;
    tween->targetScaleY = scaleY;

    if (tween->scaleX) {
        BOOL negate = TRUE;
        BOOL wrongSign = FALSE;
        if (scaleX > this->cellAnime->scaleX && stepX < 0) {
            wrongSign = TRUE;
        }
        if (!wrongSign) {
            if (scaleX >= this->cellAnime->scaleX || stepX <= 0) {
                negate = FALSE;
            }
        }
        if (negate) {
            stepX = -stepX;
        }
    } else {
        stepX = 0;
    }
    tween->scaleStepX = stepX;

    if (tween->scaleY) {
        BOOL negate = TRUE;
        BOOL wrongSign = FALSE;
        if (scaleY > this->cellAnime->scaleY && stepY < 0) {
            wrongSign = TRUE;
        }
        if (!wrongSign) {
            if (scaleY >= this->cellAnime->scaleY || stepY <= 0) {
                negate = FALSE;
            }
        }
        if (negate) {
            stepY = -stepY;
        }
    } else {
        stepY = 0;
    }
    tween->scaleStepY = stepY;

    this->cellAnime->identity = 0;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startScaleTimed(u32 relative, s16 scaleX, s16 scaleY, s32 framesX, s32 framesY, FieldChrTween * tween) {
    if (relative == 1) {
        tween->scaleStepX = scaleX / framesX;
        tween->scaleStepY = scaleY / framesY;
        scaleX += this->cellAnime->scaleX;
        scaleY += this->cellAnime->scaleY;
    } else {
        tween->scaleStepX = (scaleX - this->cellAnime->scaleX) / framesX;
        tween->scaleStepY = (scaleY - this->cellAnime->scaleY) / framesY;
    }

    tween->scaleAxes = 3;
    tween->scalePaused = 0;
    tween->scaleTimed = 1;

    tween->scaleFrame = 0;

    tween->startScaleX = this->cellAnime->scaleX;
    tween->startScaleY = this->cellAnime->scaleY;

    tween->targetScaleX = scaleX;
    tween->targetScaleY = scaleY;

    tween->scaleFramesX = framesX;
    tween->scaleFramesY = framesY;

    this->cellAnime->identity = 0;

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::endScale(BOOL snap, FieldChrTween * tween) {
    if (tween->scaleAxes != 0) {
        tween->scaleAxes = 0;

        if (snap != 0) {
            bool identity = false;
            bool unitX = false;
            bool noRot = false;

            this->cellAnime->scaleX = tween->targetScaleX;
            this->cellAnime->scaleY = tween->targetScaleY;

            this->cellAnime->fieldc0_6 = 1;

            if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                noRot = true;
            }
            if (noRot) {
                if (this->cellAnime->scaleX == 0x1000) {
                    unitX = true;
                }
            }
            if (unitX) {
                if (this->cellAnime->scaleY == 0x1000) {
                    identity = true;
                }
            }

            this->cellAnime->identity = identity;
        }
    }
}

// MATCHED 100%
BOOL clFieldChrPrim::startRotate(u32 relative, s32 angle, s32 step, s32 dir, u32 stopAtTarget, FieldChrTween * tween) {
    u16 target;
    s32 sweep;
    if (relative == 1) {
        sweep = angle;
        target = angle * dir + this->cellAnime->rot;
    } else {
        target = angle;

        if (dir > 0) {
            sweep = target - this->cellAnime->rot;
        } else {
            sweep = this->cellAnime->rot - target;
        }
    
        if (sweep < 0) {
            sweep += 0x10000;
        }

        sweep += angle & 0xFFFF0000;
    }

    tween->rotate = (sweep != 0);
    if (tween->rotate == 0) {
        return FALSE;
    }

    tween->rotatePaused = 0;
    tween->rotateTimed = 0;

    tween->rotateFrame = 0;

    tween->startRot = this->cellAnime->rot;
    tween->targetRot = target;

    tween->rotateStopAtTarget = stopAtTarget;

    tween->rotateStep = step * dir;
    tween->rotateRemaining = sweep;

    this->cellAnime->identity = 0;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChrPrim::startRotateTimed(u32 relative, s32 angle, s32 frames, s32 dir, u32 stopAtTarget, FieldChrTween * tween) {
    u16 target;
    s32 sweep;
    if (relative == 1) {
        sweep = angle;
        target = angle * dir + this->cellAnime->rot;
    } else {
        target = angle;

        if (dir > 0) {
            sweep = target - this->cellAnime->rot;
        } else {
            sweep = this->cellAnime->rot - target;
        }

        if (sweep < 0) {
            sweep += 0x10000;
        }

        sweep += angle & 0xFFFF0000;
    }

    tween->rotate = 1;
    tween->rotatePaused = 0;
    tween->rotateTimed = 1;

    tween->rotateFrame = 0;

    tween->startRot = this->cellAnime->rot;
    tween->targetRot = target;

    tween->rotateFrames = frames;

    tween->rotateStopAtTarget = stopAtTarget;

    tween->rotateStep = sweep * dir / frames;
    tween->rotateRemaining = sweep;

    this->cellAnime->identity = 0;

    return TRUE;
}

// MATCHED 100%
void clFieldChrPrim::endRotate(BOOL snap, FieldChrTween * tween) {
    if (tween->rotate != 0) {
        tween->rotate = 0;

        if (snap) {
            bool identity = false;
            bool unitX = false;
            bool noRot = false;

            this->cellAnime->rot = tween->targetRot;
            this->cellAnime->fieldc0_6 = 1;

            if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                noRot = true;
            }
            if (noRot) {
                if (this->cellAnime->scaleX == 0x1000) {
                    unitX = true;
                }
            }
            if (unitX) {
                if (this->cellAnime->scaleY == 0x1000) {
                    identity = true;
                }
            }
            this->cellAnime->identity = identity;
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::stepTween(FieldChrTween * tween) {
    if (tween->scaleAxes && !tween->scalePaused) {
        this->cellAnime->scaleX += (tween->scaleX) ? tween->scaleStepX : 0;
        this->cellAnime->scaleY += (tween->scaleY) ? tween->scaleStepY : 0;

        this->cellAnime->fieldc0_6 = 1;

        tween->scaleFrame++;
    }

    if (tween->rotate && !tween->rotatePaused) {
        this->cellAnime->rot += tween->rotateStep;

        this->cellAnime->fieldc0_6 = 1;

        tween->rotateRemaining -= (tween->rotateStep >= 0) ? tween->rotateStep : -tween->rotateStep;

        tween->rotateFrame++;
    }
}

// MATCHED 100%
void clFieldChrPrim::checkTweenEnd(FieldChrTween * tween) {
    if (tween->scaleAxes != 0 && tween->scalePaused == 0) {
        if (tween->scaleTimed == 0) {
            if (tween->scaleX) {
                if ((tween->startScaleX > tween->targetScaleX && this->cellAnime->scaleX <= tween->targetScaleX) || (tween->startScaleX < tween->targetScaleX && this->cellAnime->scaleX >= tween->targetScaleX)) {
                    bool identity = false;
                    bool unitX = false;
                    bool noRot = false;

                    this->cellAnime->scaleX = tween->targetScaleX;
                    this->cellAnime->fieldc0_6 = 1;
                    tween->scaleX = 0;

                    if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                        noRot = true;
                    }
                    if (noRot) {
                        if (this->cellAnime->scaleX == 0x1000) {
                            unitX = true;
                        }
                    }
                    if (unitX) {
                        if (this->cellAnime->scaleY == 0x1000) {
                            identity = true;
                        }
                    }
                    this->cellAnime->identity = identity;
                }
            }

            if (tween->scaleY) {
                if ((tween->startScaleY > tween->targetScaleY && this->cellAnime->scaleY <= tween->targetScaleY) || (tween->startScaleY < tween->targetScaleY && this->cellAnime->scaleY >= tween->targetScaleY)) {
                    bool identity = false;
                    bool unitX = false;
                    bool noRot = false;

                    this->cellAnime->scaleY = tween->targetScaleY;
                    this->cellAnime->fieldc0_6 = 1;
                    tween->scaleY = 0;

                    if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                        noRot = true;
                    }
                    if (noRot) {
                        if (this->cellAnime->scaleX == 0x1000) {
                            unitX = true;
                        }
                    }
                    if (unitX) {
                        if (this->cellAnime->scaleY == 0x1000) {
                            identity = true;
                        }
                    }
                    this->cellAnime->identity = identity;
                }
            }
        } else {
            if (tween->scaleFrame == tween->scaleFramesX) {
                bool identity = false;
                bool unitX = false;
                bool noRot = false;

                this->cellAnime->scaleX = tween->targetScaleX;
                this->cellAnime->fieldc0_6 = 1;
                tween->scaleX = 0;

                if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                    noRot = true;
                }
                if (noRot) {
                    if (this->cellAnime->scaleX == 0x1000) {
                        unitX = true;
                    }
                }
                if (unitX) {
                    if (this->cellAnime->scaleY == 0x1000) {
                        identity = true;
                    }
                }
                this->cellAnime->identity = identity;
            }

            if (tween->scaleFrame == tween->scaleFramesY) {
                bool identity = false;
                bool unitX = false;
                bool noRot = false;

                this->cellAnime->scaleY = tween->targetScaleY;
                this->cellAnime->fieldc0_6 = 1;
                tween->scaleY = 0;

                if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                    noRot = true;
                }
                if (noRot) {
                    if (this->cellAnime->scaleX == 0x1000) {
                        unitX = true;
                    }
                }
                if (unitX) {
                    if (this->cellAnime->scaleY == 0x1000) {
                        identity = true;
                    }
                }
                this->cellAnime->identity = identity;
            }
        }
    }

    if (tween->rotate && tween->rotatePaused == 0 && tween->rotateStopAtTarget) {
        if (tween->rotateTimed == 0) {
            if (tween->rotateRemaining <= 0) {
                bool identity = false;
                bool unitX = false;
                bool noRot = false;

                this->cellAnime->rot = tween->targetRot;
                this->cellAnime->fieldc0_6 = 1;
                tween->rotate = 0;

                if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                    noRot = true;
                }
                if (noRot) {
                    if (this->cellAnime->scaleX == 0x1000) {
                        unitX = true;
                    }
                }
                if (unitX) {
                    if (this->cellAnime->scaleY == 0x1000) {
                        identity = true;
                    }
                }
                this->cellAnime->identity = identity;
            }
        } else {
            if (tween->rotateFrame == tween->rotateFrames) {
                bool identity = false;
                bool unitX = false;
                bool noRot = false;

                this->cellAnime->rot = tween->targetRot;
                this->cellAnime->fieldc0_6 = 1;
                tween->rotate = 0;

                if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
                    noRot = true;
                }
                if (noRot) {
                    if (this->cellAnime->scaleX == 0x1000) {
                        unitX = true;
                    }
                }
                if (unitX) {
                    if (this->cellAnime->scaleY == 0x1000) {
                        identity = true;
                    }
                }
                this->cellAnime->identity = identity;
            }
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::startFlicker(u32 mode, s8 * durations, s32 count, void (clFieldChrPrim::*callbackA)(void), void (clFieldChrPrim::*callbackB)(void)) {
    this->flickerMode = mode;

    this->flickerCallbackA = callbackA;
    this->flickerCallbackB = callbackB;

    if (mode == FLICKER_3) {
        this->flickerCursor = (durations == NULL) ? &defaultFlickerDurations[1] : durations+1;
        this->flickerTimer = *this->flickerCursor++;
        this->flickerPhase = 0;

        (this->*this->flickerCallbackB)();
    } else {
        this->flickerCursor = (durations == NULL) ? &defaultFlickerDurations[24] : durations + count-2;
        this->flickerTimer = *this->flickerCursor--;
        this->flickerPhase = 1;

        (this->*this->flickerCallbackA)();
    }
}

// MATCHED 100%
void clFieldChrPrim::updateFlicker() {
    if (this->flickerMode != FLICKER_OFF && !this->flickerPaused) {
        if (--this->flickerTimer == 0) {
            if (*this->flickerCursor > 0) {
                this->flickerTimer = *this->flickerCursor;
                this->flickerCursor += (this->flickerMode == FLICKER_3) ? 1 : -1;
            } else {
                switch (this->flickerMode) {
                    case FLICKER_2: {
                        this->active = 1;
                    }
                    case FLICKER_1: {
                        this->setVisible(1);
                        break;
                    }
                    case FLICKER_3: {
                        this->setVisible(0);
                    }
                }

                this->flickerMode = FLICKER_OFF;
            }

            if (this->flickerPhase) {
                (this->*this->flickerCallbackB)();
            } else {
                (this->*this->flickerCallbackA)();
            }

            this->flickerPhase ^= 1;
        }
    }
}

// MATCHED 100%
void clFieldChrPrim::setVisible(u32 visible) {
    this->visible = visible;

    clFieldCellAnime * anime = this->cellAnime;
    if (anime != NULL) {
        if (!anime->visible && visible == 1) {
            anime->loadedCell = -1;
        }

        anime->visible = visible;
    }
}

// MATCHED 100%
void clFieldChrPrim::showCellAnime() {
    clFieldCellAnime * anime = this->cellAnime;
    if (!anime->visible) {
        anime->loadedCell = -1;
    }

    anime->visible = 1;
}

// MATCHED 100%
void clFieldChrPrim::hideCellAnime() {
    this->cellAnime->visible = 0;
}

// MATCHED 100%
void clFieldChrPrim::saveCellAnime() {
    this->clFieldChrBase::saveCellAnime();

    clFieldCellAnime * anime = this->cellAnime;

    if (anime->state == 0) {
        this->savedAnime.field11_6 = 1;
        this->savedAnime.field11_7 = 0;
    } else {
        this->savedAnime.field00 = anime->anim;
        this->savedAnime.field02 = anime->frame;
        this->savedAnime.field04 = anime->frameTimer;
        this->savedAnime.field08 = anime->animTime;
        this->savedAnime.field0c = anime->speed;
        this->savedAnime.field0e = anime->endMode;
        this->savedAnime.field0f = anime->playCount;

        this->savedAnime.field10_0 = anime->fieldc0_4;
        this->savedAnime.field10_2 = anime->ended;
        this->savedAnime.field10_3 = anime->paused;

        this->savedAnime.field12 = anime->rot;
        this->savedAnime.field14 = anime->scaleX;
        this->savedAnime.field18 = anime->scaleY;
        this->savedAnime.field1c = anime->ofsZ;

        this->savedAnime.field20 = anime->basePriorityW;

        this->savedAnime.field10_4 = anime->fieldc0_0;

        this->savedAnime.field11_0 = anime->perFrame;
        this->savedAnime.field11_7 = 1;
    }
}

// MATCHED 100%
void clFieldChrPrim::restoreCellAnime() {
    if (!this->savedAnime.field11_7) {
        if (this->savedAnime.field11_6) {
            this->recreateCellAnime();
        }

        return;
    }

    s16 anim = this->savedAnime.field00;
    s16 frame = this->savedAnime.field02;

    this->recreateCellAnime();
    this->cellAnime->initAlloc(this->field->unk_virtual_05(), this->savedAnime.field11_0, this->field->unk_virtual_06(), this->field->unk_virtual_07(), this->fieldf8->field04Res, this->fieldf8->field08, this->fieldfc->field04Raw, (this->fieldf8->field00->field08_5) ? this->fieldfc->field08 : NULL);
    this->cellAnime->func_ov003_0206a720(anim, frame);

    clFieldCellAnime * anime = this->cellAnime;
    s16 value = this->savedAnime.field0c;

    anime->baseSpeed = value;
    anime->speed = value;

    this->cellAnime->setPaused(this->savedAnime.field10_3);

    value = this->visible;
    anime = this->cellAnime;

    if (!anime->visible && value == 1) {
        anime->loadedCell = -1;
    }
    anime->visible = value;

    this->cellAnime->endMode = this->savedAnime.field0e;
    this->cellAnime->playCount = this->savedAnime.field0f;

    this->cellAnime->ended = this->savedAnime.field10_2;

    this->cellAnime->frameTimer = this->savedAnime.field04;
    this->cellAnime->animTime = this->savedAnime.field08;

    this->cellAnime->fieldc0_4 = this->savedAnime.field10_0;

    this->cellAnime->rot = this->savedAnime.field12;
    this->cellAnime->scaleX = this->savedAnime.field14;
    this->cellAnime->scaleY = this->savedAnime.field18;
    this->cellAnime->ofsZ = this->savedAnime.field1c;

    this->cellAnime->basePriorityW = this->savedAnime.field20;
    this->cellAnime->fieldc0_0 = this->savedAnime.field10_4;

    bool identity = false;
    bool unitX = false;
    bool noRot = false;

    this->cellAnime->fieldc0_6 = 1;

    if (this->cellAnime->fieldc0_4 == 0 && this->cellAnime->rot == 0) {
        noRot = true;
    }
    if (noRot) {
        if (this->cellAnime->scaleX == 0x1000) {
            unitX = true;
        }
    }
    if (unitX) {
        if (this->cellAnime->scaleY == 0x1000) {
            identity = true;
        }
    }
    this->cellAnime->identity = identity;

    if (this->hasWindowAnime) {
        this->createWindowAnime();
    }
}

// MATCHED 100%
void clFieldChrPrim::createWindowAnime() {
    this->windowAnime = ((clField *)this->field)->getFreeCellAnime();

    UnkStruct_FF8 * charRes = this->fieldf8;
    u32 size = getResCharSize(0, 0, 1, charRes->field04Res);
    VramHandle * handle = this->field->objCgVramMan->alloc(size, (u32)charRes->field08, 2);
    this->windowAnime->setup(0, 0, 1, handle, handle->offset, NULL, NULL, this->fieldf8->field04Res, this->fieldf8->field08, NULL, NULL);

    this->windowAnime->ownsChar = 1;
    this->windowAnime->state = 1;

    this->windowAnime->func_ov003_0206a720(this->cellAnime->getAnim(), this->cellAnime->getFrame());
    this->windowAnime->setPaused(1);

    this->windowAnime->basePriorityW = 0;
    this->windowAnime->priorityW = this->windowAnime->basePriorityW;

    this->windowAnime->alpha = 2;

    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWndOBJInsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3, FALSE);
    GX_SetVisibleWnd(GX_GetVisibleWnd() | GX_WNDMASK_OW);

    this->hasWindowAnime = 1;
}

// MATCHED 100%
void clFieldChrPrim::releaseWindowAnime() {
    this->windowAnime->release();
    this->hasWindowAnime = 0;
}

// MATCHED 100%
void clFieldChrPrim::cancelActions() {
    this->clFieldChrBase::cancelActions();

    this->endMove(NULL, &this->move);
    this->endRotate(FALSE, &this->tween);
    this->endScale(FALSE, &this->tween);
}

// MATCHED 100%
void clFieldChrPrim::pause() {
    this->clFieldChrBase::pause();

    if (this->move.axes != 0) {
        this->move.paused = 1;
    }

    if (this->tween.rotate) {
        this->tween.rotatePaused = 1;
    }

    if (this->tween.scaleAxes != 0) {
        this->tween.scalePaused = 1;
    }
}

// MATCHED 100%
void clFieldChrPrim::resume() {
    this->clFieldChrBase::resume();

    if (this->move.axes != 0) {
        this->move.paused = 0;
    }

    if (this->tween.rotate) {
        this->tween.rotatePaused = 0;
    }

    if (this->tween.scaleAxes != 0) {
        this->tween.scalePaused = 0;
    }
}

// MATCHED 100%
clFieldChr::clFieldChr(clFieldBase * field, u8 id, UnkStruct_0206b0f4 * spawn, u32 param4) : clFieldChrPrim(field, id, spawn, param4) {
    cpu_fill32(this->wanderPatterns, 0, sizeof(this->wanderPatterns));

    this->chrTypeMask = 0x07ffffff;

    this->defaultJumpGravity = FX32_CONST(0.3164f);
    this->defaultJumpVel = FX32_CONST(5.248f);

    this->defaultJumpTerminalVel = 0;

    this->fallAnimeFrames = 10;

    this->carrierId = -1;
    this->prevCarrierId = this->carrierId;

    this->altitude = 0;
    this->prevAltitude = 0;
    this->velZ = 0;

    this->field310 = 0;
    this->field312 = 0;
    this->field314 = 0;

    this->field2f8 = 0;

    this->field2a8 = this->field2b0 = 0;
    this->field2b4 = 0;

    this->field2ac = 0;

    this->polyMask = 0;

    this->field310_31 = 1;

    this->groundPoly = 0;

    this->shadowAnime = 0;

    this->chrBelow = NULL;
    this->field3b8 = NULL;
    this->field3bc = NULL;

    this->groundPoly = 0;
    this->prevGroundPoly = 0;

    this->field3a8 = this->field3ac = NULL;

    this->field2b0_12 = 0x3f;
    this->field2b0_18 = 0x3f;
    this->field2b0_24 = 0x3f;

    this->field2a8 |= 0x1f000000;

    this->field31c = 0;

    this->wanderCount = 0;

    if (spawn == NULL) {
        return;
    }

    this->posZ = this->prevZ = spawn->z * FX32_ONE;

    this->field2f8_0 = spawn->field10_12 * 7;

    this->field2a8_0 = spawn->field10_6;
    this->field2a8_2 = spawn->field10_8;
    this->field2a8_1 = spawn->field10_7;
    this->field2a8_5 = this->field2a8_1;
    this->field2a8_4 = 0;
    this->field2a8_7 = spawn->field10_10;
    this->field2a8_3 = spawn->field10_9;
    this->field2a8_6 = 0;

    this->defaultCollisionFlags = this->collisionFlags;

    this->field2b0_30 = spawn->field10_24;

    this->field2e4_0 = 1;

    this->field2f8_3 = spawn->field10_14;

    this->field310_8 = spawn->field10_5;
    this->field310_9 = spawn->field10_11;
    this->field310_4 = spawn->field10_15;
    this->field310_5 = spawn->field10_2;

    this->field314b = spawn->field0c;

    this->field2aa_0 = (field->unk_virtual_04() && spawn->field10_13) ? 30 : 0;

    this->shadowSize = spawn->field10_16;
    this->hasShadow = (spawn->field10_16 && !field->unk_virtual_04()) ? 1 : 0;
}

// MATCHED 100%
clFieldChr::~clFieldChr() {}

// MATCHED 100%
void clFieldChr::createCellAnime() {
    this->clFieldChrPrim::createCellAnime();

    if (!this->screen) {
        this->shadowAnime = new(this->field->unk_virtual_13(), NULL, FALSE) clFieldCellAnime;
        this->shadowAnime->visible = 0;
        this->shadowAnime->ofsZ_0 = this->id;
    }
}

// MATCHED 100%
void clFieldChr::recreateCellAnime() {
    this->clFieldChr::createCellAnime();
}

// MATCHED 100%
void clFieldChr::releaseCellAnime() {
    this->clGuideMapChr::releaseCellAnime();

    delete this->shadowAnime;
    this->shadowAnime = NULL;
}

// MATCHED 100%
void clFieldChr::initCellAnime(UnkStruct_FF8 * charRes, UnkStruct_FFC * plttRes, u32 param3, s16 speed) {
    this->clFieldChrPrim::initCellAnime(charRes, plttRes, param3, speed);

    if (this->shadowAnime != NULL) {
        UnkStruct_FF8 * shadowCharRes = data_ov004_0210fda8->field6c4;
        UnkStruct_FFC * shadowPlttRes = data_ov004_0210fda8->field1030;
        this->shadowAnime->initAlloc(this->field->unk_virtual_05(), 0, this->field->unk_virtual_06(), this->field->unk_virtual_07(), shadowCharRes->field04Res, shadowCharRes->field08, shadowPlttRes->field04Raw, NULL);

        clFieldCellAnime * anime;
        u32 visible = this->hasShadow;
        anime = this->shadowAnime;

        if (!anime->visible && visible == 1) {
            anime->loadedCell = -1;
        }
        anime->visible = visible;
    }
}

// MATCHED 100%
void clFieldChr::unloadCellAnime() {
    this->clFieldChrPrim::unloadCellAnime();
    if (this->shadowAnime != NULL && this->shadowAnime->state != 0) {
        this->shadowAnime->release();
    }
}

// MATCHED 100%
void clFieldChr::init(clFieldBase * field, s8 id) {
    cpu_fill32(&this->field10, 0, sizeof(this->field10));
    this->field10.fieldbc = this;
    this->field10.fieldac_0 = 1;

    this->field31c = 0;

    this->wanderCount = 0;

    this->field = field;

    this->id = id;

    this->screen = field->unk_virtual_04();

    this->move.axes = 0;
    this->orbit.active = 0;
    this->tween.active = 0;

    this->velX = this->velY = 0;
    
    this->cellAnime = NULL;

    this->prevCarrierId = this->carrierId = -1;

    this->velZ = this->prevAltitude = this->altitude = 0;

    this->airborne = 0;

    this->field2b0_0b = 0;

    this->field2b4 = 0;
    this->field2ac = 0;

    this->mapContact = 0;
    this->prevMapContact = 0;

    this->field310_31 = 1;

    this->shadowAnime = NULL;

    this->field3a8 = NULL;
    this->chrBelow = NULL;
    this->field3b8 = NULL;
    this->field3bc = NULL;

    this->groundPoly = 0;
    this->prevGroundPoly = 0;

    this->field3a8 = NULL;
    this->field3ac = NULL;

    this->field2aa_0 = (this->screen) ? 30 : 0;
}

// MATCHED 100%
void clFieldChr::selectAnime() {
    clFieldCellAnime * anime = this->cellAnime;

    if (anime->state != 0) {
        u32 action = ACTION_NONE;

        switch (this->animeMode) {
            case ANIME_MODE_0: {
                if (anime->playCount <= 0) {
                    action = ACTION_6;
                }
                break;
            }
            case ANIME_MODE_4: {
                action = ACTION_2;
            }
            case ANIME_MODE_1: {
                if (this->fieldf8->field00->field08_3) {
                    u32 dirCount = data_ov003_0207e50c[this->fieldf8->field00->field08_1];
                    if (dirCount <= anime->getAnim() && this->cellAnime->getAnim() < dirCount * 2) {
                        action = ACTION_2;
                    }
                }

                clFieldCellAnime * anime = this->cellAnime;
                if (anime->playCount == 0 && this->moveState != MOVE_STATE_IDLE) {
                    anime->endMode = 0;
                    anime->playCount = -1;
                    anime->ended = 0;
                }
                break;
            }
            case ANIME_MODE_2:
            case ANIME_MODE_3: {
                if (this->moveState == MOVE_STATE_MOVING) {
                    action = (this->prevMoveState == MOVE_STATE_IDLE) ? ACTION_1 : ACTION_2;
                } else if (this->moveState == MOVE_STATE_FALLING) {
                    action = (this->fallFrames >= this->fallAnimeFrames || this->fell) ? ACTION_5 : ACTION_4;
                } else if (this->moveState == MOVE_STATE_RISING) {
                    action = ACTION_4;
                } else if (this->moveState == MOVE_STATE_IDLE && anime->playCount <= 0) {
                    action = ACTION_3;
                }
                break;
            }
            case ANIME_MODE_5: {
                if (this->moveState == MOVE_STATE_MOVING) {
                    action = (this->prevMoveState == MOVE_STATE_IDLE) ? ACTION_1 : ACTION_2;
                } else if (this->moveState == MOVE_STATE_FALLING) {
                    action = (this->fallFrames >= this->fallAnimeFrames || this->fell) ? ACTION_5 : ACTION_4;
                } else if (this->moveState == MOVE_STATE_RISING) {
                    action = ACTION_4;
                } else if (anime->playCount <= 0) {
                    action = ACTION_3;
                }
            }
        }

        this->cellAnime->speed = this->cellAnime->baseSpeed;

        this->playAction(action, TRUE);

        anime = this->shadowAnime;
        if (anime != NULL) {
            if (this->visible && this->hasShadow) {
                s32 dist = this->shadowDist;
                if (dist > 0) {
                    u32 shadowAnim = shadowAnimBySize[this->shadowSize];
                    if (this->shadowSize-1 <= 1 && dist < 0x14000) {
                        shadowAnim += (dist < 0xa000) ? 2 : 1;
                    }
                    if (shadowAnim != anime->getAnim()) {
                        this->shadowAnime->func_ov003_0206a720(shadowAnim, -1);
                    }

                    clFieldCellAnime * anime = this->shadowAnime;
                    if (!anime->visible) {
                        anime->loadedCell = -1;
                    }
                    anime->visible = 1;
                } else {
                    anime->visible = 0;
                }
            } else {
                anime->visible = 0;
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::playAction(u32 action, BOOL updateBounds) {
    s32 anim = this->cellAnime->getAnim();
    s32 frame = -1;
    u8 paused = false;

    if (action == ACTION_6) {
        paused = true;
    } else if (action != ACTION_NONE) {
        FieldAnimeRes * res = this->fieldf8->field00;
        if (res->field08_1 == 0) {
            if (action == ACTION_3) {
                frame = 0;
                paused = true;
            }
        } else {
            u8 dirCount = data_ov003_0207e50c[res->field08_1];

            anim = (res->field08_1 == 2) ? this->facing : data_ov003_0207e510[this->facing];

            switch (action) {
                case ACTION_3: {
                    if (res->field08_3) {
                        anim += dirCount;
                    } else {
                        frame = 0;
                        paused = true;
                    }
                    break;
                }
                case ACTION_5: {
                    if (res->field08_4) {
                        anim += dirCount * 2;
                    }

                    if (res->field08_3) {
                        anim += dirCount;
                    }

                    if (anim == this->cellAnime->getAnim()) {
                        paused = this->cellAnime->paused;
                    }
                    break;
                }
                case ACTION_4: {
                    if (res->field08_4) {
                        anim += dirCount;
                    }

                    if (res->field08_3) {
                        anim += dirCount;
                    }

                    if (anim == this->cellAnime->getAnim()) {
                        paused = this->cellAnime->paused;
                    }
                    break;
                }
                case ACTION_1: {
                    frame = 1;
                }
            }
        }

        if (anim != this->cellAnime->getAnim()) {
            this->playAnime(anim, frame, 0, updateBounds);
        }
    }

    this->cellAnime->setPaused(paused);
}

// MATCHED 100%
void clFieldChr::calcScreenPos() {
    if (this->active || this->visible) {
        clFieldMap * map = this->field->map;

        s32 x = (this->posX >> 4) - (map->work.scrollX & ~0xff);
        this->screenX = (x + 0x1000) >> 8;

        s32 y = ((this->posY - this->posZ) >> 4) - (map->work.scrollY & ~0xff);
        this->screenY = (y + 0x1000) >> 8;
    }
}

// MATCHED 100%
void clFieldChr::updateXform() {
    if (this->canDraw()) {
        this->cellAnime->ofsX = (this->screenX + this->drawOfsX) << FX32_SHIFT;
        this->cellAnime->ofsY = (this->screenY + this->drawOfsY) << FX32_SHIFT;

        this->field246_7 = 0;

        if (this->screen) {
            this->cellAnime->ofsZ_6 = 0x100000 - ((this->posY + this->boundsBottom) >> 4);
        } else {
            s32 tmp;
            clFieldCellAnime * anime = this->cellAnime;
            tmp = anime->mtx._32;

            anime->updateXform();
            anime->mtx._32 = tmp - (0xf - this->cellAnime->ofsZ_28);

            tmp = (this->posY >> FX32_SHIFT) - (this->field->map->work.scrollY >> 8);
            s32 depth = this->func_ov004_0209ca10();
            func_ov006_0212220c(&anime->mtx, tmp + 0x10, this->boundsHeight / FX32_ONE, depth, this->boundsBottom / FX32_ONE);

            anime = this->shadowAnime;
            if (anime != NULL && anime->visible && this->shadowDist > 0) {
                anime->ofsX = this->screenX << FX32_SHIFT;

                this->shadowAnime->ofsY = (this->screenY << FX32_SHIFT) + this->shadowDist;

                clFieldCellAnime * anime = this->shadowAnime;
                anime->updateXform();
                anime->mtx._32 = 0;

                func_ov006_0212220c(&anime->mtx, tmp + 0x10, 0, 8, 0);
            }
        }

        if (this->hasWindowAnime) {
            this->windowAnime->copyState(this->cellAnime);
            this->windowAnime->updateXform();
        }
    }
}

// MATCHED 100%
s32 clFieldChr::func_ov004_0209ca10() {
    if (this->field2b0_30 != 0) {
        return (this->boundsBottom - this->boundsTop) / FX32_ONE;
    }
    return 0;
}

// MATCHED 100%
void clFieldChr::updateCellAnimeXform() {
    this->cellAnime->updateXform();
}

// MATCHED 100%
void clFieldChr::update() {
    if (!this->skipUpdate) {
        this->updateFlicker();

        if (this->active) {
            this->updateAutoMove();

            this->stepMove(&this->move);
            this->stepOrbit(&this->orbit);

            this->applyVelocity();
            this->moveWithCarrier();

            this->checkMoveEnd(&this->move);
            this->checkOrbitEnd(&this->orbit);

            this->updateMapRange();
        }

        if (this->visible) {
            this->stepTween(&this->tween);
            this->checkTweenEnd(&this->tween);
        }
    }
}

// MATCHED 100%
void clFieldChr::postUpdate() {
    if (this->field2f8_22) {
        ((clField *)this->field)->unk_virtual_21(this);

        if (this->carrierId != -1) {
            if (this->field2f8_14) {
                this->carrierId = -1;
            } else {
                this->endJump();
            }
        }

        this->updateShadowHeight();

        this->field2f8_22 = 0;
    }

    this->updateMoveState();

    this->interruptMove(&this->move);
    this->interruptOrbit(&this->orbit);

    this->updateHopShake();
}

// MATCHED 100%
void clFieldChr::moveWithCarrier() {
    if (this->prevCarrierId != -1) {
        clFieldChr * carrier = (clFieldChr *)this->field->field20[this->prevCarrierId];

        this->posX += carrier->posX - carrier->prevX; 
        this->posY += carrier->posY - carrier->prevY;

        s32 groundZ = this->posZ - this->altitude;
        s32 carrierDz = carrier->posZ - carrier->prevZ;

        if (carrierDz != 0 || this->field310_4) {
            if (carrierDz < 0 && !this->airborne) {
                this->posZ += carrierDz;
            }

            this->altitude = carrier->altitude + carrier->chrBoxHeight;
        }

        if (carrier->posZ + carrier->chrBoxHeight - this->posZ > 0) {
            this->posZ += carrier->posZ + carrier->chrBoxHeight - this->posZ;
        }

        if (this->altitude < 0) {
            this->altitude = this->posZ - groundZ;
        }
    }
}

// MATCHED 100%
void clFieldChr::applyVelocity() {
    if (this->airborne) {
        this->updateJump();
    } else {
        this->posZ += this->velZ;
        this->altitude += this->velZ;
    }

    this->posX += this->velX;
    this->posY += this->velY;
}

// MATCHED 100%
void clFieldChr::updateBounds() {
    if (this->fieldf8->field0c == NULL) {
        this->setDefaultBounds();
        return;
    }

    fx32 oldLeft = this->mapBoxLeft;
    fx32 oldRight = this->mapBoxRight;
    fx32 oldTop = this->mapBoxTop;
    fx32 oldBottom = this->mapBoxBottom;
    fx32 oldHeight = this->mapBoxHeight;

    s32 anim = (this->cellAnime->getAnim() < this->fieldf8->animCount) ? this->cellAnime->getAnim() : 0;

    UnkStruct_FF8_24 * entry = &this->fieldf8->animBoxes[anim];
    UnkStruct_FF8_18 * box = &this->fieldf8->chrBoxes[entry->chrBox];
    this->setChrHitBox(box->x, box->y, box->width, box->depth, box->height);
    box = &this->fieldf8->mapBoxes[entry->mapBox];

    this->setMapHitBox(box->x, box->y, box->width, box->depth, box->height);
    box = &this->fieldf8->boundsBoxes[entry->bounds];

    s32 x = box->x;
    u8 depth = box->depth;
    u8 height = box->height;
    u8 width = box->width;
    s32 y = box->y;

    this->boundsLeft = x << FX32_SHIFT;
    this->boundsRight = this->boundsLeft + (width << FX32_SHIFT);
    this->boundsBottom = y << FX32_SHIFT;
    this->boundsTop = this->boundsBottom + (-depth << FX32_SHIFT);
    this->boundsHeight = height << FX32_SHIFT;

    if (this->getChrType() != 8) {
        if (this->collideWallsOn) {
            if (this->mapBoxLeft != oldLeft || this->mapBoxRight != oldRight || this->mapBoxTop != oldTop || this->mapBoxBottom != oldBottom || this->mapBoxHeight != oldHeight) {
                this->field2b4_13 = 1;
                this->needPushOut = 1;
            }
        }

        this->forceGround = 1;
    }
}

// MATCHED 100%
void clFieldChr::setDefaultBounds() {
    this->setChrHitBox(-8, 0, 16, 8, 32);
    this->setMapHitBox(-8, 0, 16, 8, 32);

    this->boundsLeft = FX32_CONST(-8);
    this->boundsRight = this->boundsLeft + FX32_CONST(16);
    this->boundsBottom = 0;
    this->boundsTop = this->boundsBottom + FX32_CONST(-8);
    this->boundsHeight = FX32_CONST(32);
}

// MATCHED 100%
void clFieldChr::setChrHitBox(s8 x, s8 y, u8 width, u16 depth, u16 height) {
    this->chrBoxLeft = x << FX32_SHIFT;
    this->chrBoxRight = this->chrBoxLeft + (width << FX32_SHIFT);
    this->chrBoxBottom = y << FX32_SHIFT;
    this->chrBoxTop = this->chrBoxBottom + (-depth << FX32_SHIFT);
    this->chrBoxHeight = height << FX32_SHIFT;
    this->chrBoxMidY = (this->chrBoxTop + this->chrBoxBottom) / 2;

    this->field27c = FX_Atan2(this->chrBoxLeft, this->chrBoxMidY);
    this->field280 = FX_Atan2(this->chrBoxLeft, -this->chrBoxMidY);
    this->field284 = FX_Atan2(this->chrBoxRight, -this->chrBoxMidY);
    this->field288 = FX_Atan2(this->chrBoxRight, this->chrBoxMidY);
}

// MATCHED 100%
void clFieldChr::setMapHitBox(s8 x, s8 y, u8 width, u16 depth, u16 height) {
    this->mapBoxLeft = x << FX32_SHIFT;
    this->mapBoxRight = this->mapBoxLeft + (width << FX32_SHIFT);
    this->mapBoxBottom = y << FX32_SHIFT;
    this->mapBoxTop = this->mapBoxBottom + (-depth << FX32_SHIFT);
    this->mapBoxHeight = height << FX32_SHIFT;
}


static inline fx32 overlapDepth(fx32 a, fx32 b, fx32 c, fx32 d) {
    a -= b;
    c -= d;

    return MATH_IMin(a, c);
}

// MATCHED 100% -- NOTE: a bit hacky, with goto instructions and weird inlines
void clFieldChr::collideWithChrs(clFieldChr * first) {
    fx32 aLeft;
    fx32 aRight;
    fx32 aBottom;
    fx32 bLeft;
    fx32 bRight;
    fx32 bTop;
    fx32 bBottom;
    fx32 aPrevLeft;
    fx32 aPrevRight;
    fx32 aPrevTop;
    fx32 aPrevBottom;
    fx32 bPrevLeft;
    fx32 bPrevRight;
    fx32 bPrevTop;
    fx32 bPrevBottom;
    BOOL overlaps;
    fx32 zA;
    fx32 zB;
    s32 side;
    fx32 dxA;
    fx32 dyA;
    fx32 dzA;
    fx32 dzB;
    fx32 lowerDz;
    u32 upperTouch;
    u32 lowerTouch;
    BOOL vertHit;
    fx32 lowLeft;
    fx32 lowRight;
    fx32 lowTop;
    fx32 lowBottom;

    for (clFieldChr * other = first; other != NULL; other = (clFieldChr *)other->field08) {
        if (this->id == other->id) {
            continue;
        }

        if (!other->active) {
            continue;
        }

        if (other->fieldd3_2) {
            continue;
        }

        if (other->getChrType() == 9) {
            continue;
        }

        if (other->getChrType() == 10) {
            continue;
        }

        u32 maskA = (this->chrTypeMask >> (other->getChrType() * 3)) & 7;
        u32 maskB = (other->chrTypeMask >> (this->getChrType() * 3)) & 7;

        if (maskA == 0 || maskB == 0) {
            continue;
        }

        u32 blockA;
        u32 touchA;
        u32 blockB;
        u32 touchB;

        this->func_ov004_020a4578(other, &blockA, &touchA, &blockB, &touchB);

        if ((blockA | touchA) == 0) {
            continue;
        }

        fx32 prevZA = this->prevZ;
        fx32 prevZB = other->prevZ;
        u32 modeA = other->field2b4_12 ? 1 : this->field2b0_30;
        fx32 prevTopZA = (modeA == 2) ? FX32_MAX : prevZA + this->chrBoxHeight;
        u32 modeB = this->field2b4_12 ? 1 : other->field2b0_30;
        fx32 prevTopZB = (modeB == 2) ? FX32_MAX : prevZB + other->chrBoxHeight;
        fx32 prevOverlapZ = overlapDepth(prevTopZA, prevZB, prevTopZB, prevZA);

        aLeft = this->chrBoxLeft;
        aRight = this->chrBoxRight;
        fx32 aTop = this->chrBoxTop - this->chrBoxMidY;
        aBottom = this->chrBoxBottom - this->chrBoxMidY;
        bLeft = other->chrBoxLeft;
        bRight = other->chrBoxRight;
        bTop = other->chrBoxTop - other->chrBoxMidY;
        bBottom = other->chrBoxBottom - other->chrBoxMidY;

        if (modeA == 0 && prevZA < prevZB) {
            if (prevOverlapZ > 0) {
                aLeft = FX_Div(FX_Mul(aLeft, prevOverlapZ), this->chrBoxHeight);
                aRight = FX_Div(FX_Mul(aRight, prevOverlapZ), this->chrBoxHeight);
                aTop = FX_Div(FX_Mul(aTop, prevOverlapZ), this->chrBoxHeight);
                aBottom = FX_Div(FX_Mul(aBottom, prevOverlapZ), this->chrBoxHeight);
            } else {
                aLeft = aRight = aTop = aBottom = 0;
            }

            modeA |= 0x80000000;
        } else if (modeB == 0 && prevZB < prevZA) {
            if (prevOverlapZ < other->chrBoxHeight) {
                bLeft = FX_Div(FX_Mul(bLeft, prevOverlapZ), other->chrBoxHeight);
                bRight = FX_Div(FX_Mul(bRight, prevOverlapZ), other->chrBoxHeight);
                bTop = FX_Div(FX_Mul(bTop, prevOverlapZ), other->chrBoxHeight);
                bBottom = FX_Div(FX_Mul(bBottom, prevOverlapZ), other->chrBoxHeight);
            } else {
                bLeft = bRight = bTop = bBottom = 0;
            }

            modeB |= 0x80000000;
        }

        aPrevLeft = this->prevX + aLeft;
        aPrevRight = this->prevX + aRight;
        aPrevTop = this->chrBoxMidY + (this->prevY + aTop);
        aPrevBottom = this->chrBoxMidY + (this->prevY + aBottom);
        bPrevLeft = other->prevX + bLeft;
        bPrevRight = other->prevX + bRight;
        bPrevTop = other->chrBoxMidY + (other->prevY + bTop);
        bPrevBottom = other->chrBoxMidY + (other->prevY + bBottom);
        fx32 prevOverlapX = overlapDepth(aPrevRight, bPrevLeft, bPrevRight, aPrevLeft);

        fx32 prevOverlapY = overlapDepth(aPrevBottom, bPrevTop, bPrevBottom, aPrevTop);

        if (prevOverlapX <= 0 || prevOverlapY <= 0 || prevOverlapZ <= 0) {
            aLeft = this->chrBoxLeft;
            aRight = this->chrBoxRight;
            fx32 aCurLeft = this->posX + aLeft;
            fx32 aCurRight = this->posX + aRight;

            fx32 aSweepLeft = (aCurLeft < aPrevLeft) ? aCurLeft : aPrevLeft;

            fx32 aSweepRight = (aCurRight > aPrevRight) ? aCurRight : aPrevRight;
            bLeft = other->chrBoxLeft;
            bRight = other->chrBoxRight;
            fx32 bCurLeft = other->posX + bLeft;
            fx32 bCurRight = other->posX + bRight;
            fx32 bSweepLeft = (bCurLeft < bPrevLeft) ? bCurLeft : bPrevLeft;
            fx32 bSweepRight = (bCurRight > bPrevRight) ? bCurRight : bPrevRight;
            fx32 sweepOverlapX = overlapDepth(aSweepRight, bSweepLeft, bSweepRight, aSweepLeft);

            if (sweepOverlapX < 0) {
                continue;
            }

            overlaps = TRUE;

            if (sweepOverlapX == 0) {
                fx32 curOverlapX = overlapDepth(aCurRight, bCurLeft, bCurRight, aCurLeft);

                if (curOverlapX < 0) {
                    continue;
                }

                overlaps = FALSE;
            }

            aTop = this->chrBoxTop - this->chrBoxMidY;
            aBottom = this->chrBoxBottom - this->chrBoxMidY;
            fx32 aCurTop = this->chrBoxMidY + (this->posY + aTop);
            fx32 aCurBottom = this->chrBoxMidY + (this->posY + aBottom);
            fx32 aSweepTop = (aCurTop < aPrevTop) ? aCurTop : aPrevTop;
            fx32 aSweepBottom = (aCurBottom > aPrevBottom) ? aCurBottom : aPrevBottom;
            bTop = other->chrBoxTop - other->chrBoxMidY;
            bBottom = other->chrBoxBottom - other->chrBoxMidY;
            fx32 bCurTop = other->chrBoxMidY + (other->posY + bTop);
            fx32 bCurBottom = other->chrBoxMidY + (other->posY + bBottom);
            fx32 bSweepTop = (bCurTop < bPrevTop) ? bCurTop : bPrevTop;
            fx32 bSweepBottom = (bCurBottom > bPrevBottom) ? bCurBottom : bPrevBottom;
            fx32 sweepOverlapY = overlapDepth(aSweepBottom, bSweepTop, bSweepBottom, aSweepTop);

            if (sweepOverlapY < 0) {
                continue;
            }

            if (sweepOverlapY == 0) {
                if (sweepOverlapX == 0) {
                    continue;
                }

                fx32 curOverlapY = overlapDepth(aCurBottom, bCurTop, bCurBottom, aCurTop);

                if (curOverlapY < 0) {
                    continue;
                }

                overlaps = FALSE;
            }

            zA = this->posZ;
            fx32 aSweepTopZ = (modeA == 2) ? FX32_MAX : zA + this->chrBoxHeight;
            fx32 aSweepBaseZ = (zA < prevZA) ? zA : prevZA;

            if (aSweepTopZ <= prevTopZA) {
                aSweepTopZ = prevTopZA;
            }

            zB = other->posZ;
            fx32 bSweepTopZ = (modeB == 2) ? FX32_MAX : zB + other->chrBoxHeight;
            fx32 bSweepBaseZ = (zB < prevZB) ? zB : prevZB;

            if (bSweepTopZ <= prevTopZB) {
                bSweepTopZ = prevTopZB;
            }

            if (overlaps && aSweepBaseZ >= bSweepTopZ) {
                this->func_ov004_020a40c8(other, modeB, bSweepLeft, bSweepRight, bSweepTop, bSweepBottom, bSweepTopZ);
            }

            if (prevOverlapZ <= 0 && (sweepOverlapX == 0 || sweepOverlapY == 0)) {
                continue;
            }

            fx32 sweepOverlapZ = overlapDepth(aSweepTopZ, bSweepBaseZ, bSweepTopZ, aSweepBaseZ);

            if (sweepOverlapZ < 0) {
                continue;
            }

            if (this->getChrType() != 8) {
                if (aSweepTopZ == bSweepBaseZ && !other->field310_4 && this->posZ == this->prevZ) {
                    continue;
                }

                if (bSweepTopZ == aSweepBaseZ && !this->field310_4 && other->posZ == other->prevZ) {
                    continue;
                }
            }

            s32 bestT = 0x80000000;

            if (prevOverlapZ <= 0) {
                dzA = this->deltaZ();
                dzB = other->deltaZ();
                s32 rel = dzA - dzB;

                if (prevZA < prevZB) {
                    bestT = (rel == 0) ? 0 : ((prevTopZA - prevZB) << FX32_SHIFT) / -rel;
                    side = 0x10;
                } else {
                    bestT = (rel == 0) ? 0 : ((prevTopZB - prevZA) << FX32_SHIFT) / rel;
                    side = 0x20;
                }
            }

            if (prevOverlapY <= 0 && sweepOverlapX > 0 && sweepOverlapZ > 0) {
                dyA = this->deltaY();
                s32 rel = dyA - other->deltaY();

                if (this->prevY + this->chrBoxMidY < other->prevY + other->chrBoxMidY) {
                    s32 t = (rel == 0) ? 0 : ((aPrevBottom - bPrevTop) << FX32_SHIFT) / -rel;

                    if (bestT <= t) {
                        bestT = t;
                        side = 4;
                    }
                } else {
                    s32 t = (rel == 0) ? 0 : ((bPrevBottom - aPrevTop) << FX32_SHIFT) / rel;

                    if (bestT <= t) {
                        bestT = t;
                        side = 1;
                    }
                }
            }

            if (prevOverlapX <= 0 && sweepOverlapY > 0 && sweepOverlapZ > 0) {
                dxA = this->deltaX();
                s32 rel = dxA - other->deltaX();

                if (aPrevLeft < bPrevLeft) {
                    s32 t = (rel == 0) ? 0 : ((aPrevRight - bPrevLeft) << FX32_SHIFT) / -rel;

                    if (bestT <= t) {
                        side = 2;
                    }
                } else {
                    s32 t = (rel == 0) ? 0 : ((bPrevRight - aPrevLeft) << FX32_SHIFT) / rel;

                    if (bestT <= t) {
                        side = 8;
                    }
                }
            }

            u32 lowerMask;
            clFieldChr * upper;
            clFieldChr * lower;
            u32 upperBlock;
            u8 lowerMode;
            fx32 upperDz;
            u32 lowerBlock;

            u32 bothMask = maskA & maskB;

            switch (side) {
                case 2:
                    if (bothMask & 1) {
                        if (overlaps) {
                            if (modeA & 0x80000000) {
                                if (blockA) {
                                    this->posX = this->prevX;
                                }

                                if (blockB) {
                                    other->posX = this->posX + aRight - bLeft;

                                    if (other->posX < other->prevX) {
                                        other->posX = other->prevX;
                                    } else {
                                        other->field2f8_22 = 1;
                                    }
                                }
                            } else if (modeB & 0x80000000) {
                                if (blockB) {
                                    other->posX = other->prevX;
                                }

                                if (blockA) {
                                    this->posX = other->posX + bLeft - aRight;

                                    if (this->posX > this->prevX) {
                                        this->posX = this->prevX;
                                    } else {
                                        this->field2f8_22 = 1;
                                    }
                                }
                            } else if (dxA <= 0) {
                                if (blockB) {
                                    other->posX = this->prevX + aRight - bLeft;
                                    other->field2f8_22 = 1;
                                } else if (blockA) {
                                    this->posX = this->prevX;
                                }
                            } else if (blockA) {
                                this->posX = other->posX + bLeft - aRight;

                                if (this->posX < this->prevX) {
                                    this->posX = this->prevX;
                                } else {
                                    this->field2f8_22 = 1;
                                }
                            }
                        }

                        if (blockA) {
                            this->chrContact |= 2;
                            this->field2ac |= 1 << other->id;
                        }

                        if (blockB) {
                            other->chrContact |= 8;
                            other->field2ac |= 1 << this->id;
                        }

                        if (touchA) {
                            if (this->field3b8 == NULL || (other->field310_5 == 0 && this->field3bc != other) || (other->field310_5 == 5 && (this->field3bc != other || this->field22c != this->field22e))) {
                                this->field3b8 = other;
                                this->field2b0_6 = 2;
                            }
                        }

                        if (touchB) {
                            if (other->field3b8 == NULL || (this->field310_5 == 0 && other->field3bc != this) || (this->field310_5 == 5 && (other->field3bc != this || other->field22c != other->field22e))) {
                                other->field3b8 = this;
                                other->field2b0_6 = 8;
                            }
                        }
                    }
                    break;
                case 8:
                    if (bothMask & 1) {
                        if (overlaps) {
                            if (modeA & 0x80000000) {
                                if (blockA) {
                                    this->posX = this->prevX;
                                }

                                if (blockB) {
                                    other->posX = this->posX + aLeft - bRight;

                                    if (other->posX > other->prevX) {
                                        other->posX = other->prevX;
                                    } else {
                                        other->field2f8_22 = 1;
                                    }
                                }
                            } else if (modeB & 0x80000000) {
                                if (blockB) {
                                    other->posX = other->prevX;
                                }

                                if (blockA) {
                                    this->posX = other->posX + bRight - aLeft;

                                    if (this->posX < this->prevX) {
                                        this->posX = this->prevX;
                                    } else {
                                        this->field2f8_22 = 1;
                                    }
                                }
                            } else if (dxA >= 0) {
                                if (blockB) {
                                    other->posX = this->prevX + aLeft - bRight;
                                    other->field2f8_22 = 1;
                                } else if (blockA) {
                                    this->posX = this->prevX;
                                }
                            } else if (blockA) {
                                this->posX = other->posX + bRight - aLeft;

                                if (this->posX > this->prevX) {
                                    this->posX = this->prevX;
                                } else {
                                    this->field2f8_22 = 1;
                                }
                            }
                        }

                        if (blockA) {
                            this->chrContact |= 8;
                            this->field2ac |= 1 << other->id;
                        }

                        if (blockB) {
                            other->chrContact |= 2;
                            other->field2ac |= 1 << this->id;
                        }

                        if (touchA) {
                            if (this->field3b8 == NULL || (other->field310_5 == 0 && this->field3bc != other) || (other->field310_5 == 5 && (this->field3bc != other || this->field22c != this->field22e))) {
                                this->field3b8 = other;
                                this->field2b0_6 = 8;
                            }
                        }

                        if (touchB) {
                            if (other->field3b8 == NULL || (this->field310_5 == 0 && other->field3bc != this) || (this->field310_5 == 5 && (other->field3bc != this || other->field22c != other->field22e))) {
                                other->field3b8 = this;
                                other->field2b0_6 = 2;
                            }
                        }
                    }
                    break;
                case 4:
                    if (bothMask & 1) {
                        if (overlaps) {
                            if (modeA & 0x80000000) {
                                if (blockA) {
                                    this->posY = this->prevY;
                                }

                                if (blockB) {
                                    other->posY = this->chrBoxMidY + (this->posY + aBottom) - bTop - other->chrBoxMidY;

                                    if (other->posY < other->prevY) {
                                        other->posY = other->prevY;
                                    } else {
                                        other->field2f8_22 = 1;
                                    }
                                }
                            } else if (modeB & 0x80000000) {
                                if (blockB) {
                                    other->posY = other->prevY;
                                }

                                if (blockA) {
                                    this->posY = other->chrBoxMidY + (other->posY + bTop) - aBottom - this->chrBoxMidY;

                                    if (this->posY > this->prevY) {
                                        this->posY = this->prevY;
                                    } else {
                                        this->field2f8_22 = 1;
                                    }
                                }
                            } else if (dyA <= 0) {
                                if (blockB) {
                                    other->posY = this->chrBoxMidY + (this->prevY + aBottom) - bTop - other->chrBoxMidY;
                                    other->field2f8_22 = 1;
                                } else if (blockA) {
                                    this->posY = this->prevY;
                                }
                            } else if (blockA) {
                                this->posY = other->chrBoxMidY + (other->posY + bTop) - aBottom - this->chrBoxMidY;

                                if (this->posY < this->prevY) {
                                    this->posY = this->prevY;
                                } else {
                                    this->field2f8_22 = 1;
                                }
                            }
                        }

                        if (blockA) {
                            this->chrContact |= 4;
                            this->field2ac |= 1 << other->id;
                        }

                        if (blockB) {
                            other->chrContact |= 1;
                            other->field2ac |= 1 << this->id;
                        }

                        if (touchA) {
                            if (this->field3b8 == NULL || (other->field310_5 == 0 && this->field3bc != other) || (other->field310_5 == 5 && (this->field3bc != other || this->field22c != this->field22e))) {
                                this->field3b8 = other;
                                this->field2b0_6 = 4;
                            }
                        }

                        if (touchB) {
                            if (other->field3b8 == NULL || (this->field310_5 == 0 && other->field3bc != this) || (this->field310_5 == 5 && (other->field3bc != this || other->field22c != other->field22e))) {
                                other->field3b8 = this;
                                other->field2b0_6 = 1;
                            }
                        }
                    }
                    break;
                case 1:
                    if (bothMask & 1) {
                        if (overlaps) {
                            if (modeA & 0x80000000) {
                                if (blockA) {
                                    this->posY = this->prevY;
                                }

                                if (blockB) {
                                    other->posY = this->chrBoxMidY + (this->posY + aTop) - bBottom - other->chrBoxMidY;

                                    if (other->posY > other->prevY) {
                                        other->posY = other->prevY;
                                    } else {
                                        other->field2f8_22 = 1;
                                    }
                                }
                            } else if (modeB & 0x80000000) {
                                if (blockB) {
                                    other->posY = other->prevY;
                                }

                                if (blockA) {
                                    this->posY = other->chrBoxMidY + (other->posY + bBottom) - aTop - this->chrBoxMidY;

                                    if (this->posY < this->prevY) {
                                        this->posY = this->prevY;
                                    } else {
                                        this->field2f8_22 = 1;
                                    }
                                }
                            } else if (dyA >= 0) {
                                if (blockB) {
                                    other->posY = this->chrBoxMidY + (this->prevY + aTop) - bBottom - other->chrBoxMidY;
                                    other->field2f8_22 = 1;
                                } else if (blockA) {
                                    this->posY = this->prevY;
                                }
                            } else if (blockA) {
                                this->posY = other->chrBoxMidY + (other->posY + bBottom) - aTop - this->chrBoxMidY;

                                if (this->posY > this->prevY) {
                                    this->posY = this->prevY;
                                } else {
                                    this->field2f8_22 = 1;
                                }
                            }
                        }

                        if (blockA) {
                            this->chrContact |= 1;
                            this->field2ac |= 1 << other->id;
                        }

                        if (blockB) {
                            other->chrContact |= 4;
                            other->field2ac |= 1 << this->id;
                        }

                        if (touchA) {
                            if (this->field3b8 == NULL || (other->field310_5 == 0 && this->field3bc != other) || (other->field310_5 == 5 && (this->field3bc != other || this->field22c != this->field22e))) {
                                this->field3b8 = other;
                                this->field2b0_6 = 1;
                            }
                        }

                        if (touchB) {
                            if (other->field3b8 == NULL || (this->field310_5 == 0 && other->field3bc != this) || (this->field310_5 == 5 && (other->field3bc != this || other->field22c != other->field22e))) {
                                other->field3b8 = this;
                                other->field2b0_6 = 4;
                            }
                        }
                    }
                    break;
                case 0x10:
                    goto label10;
                case 0x20:
                    goto label20;
            }

        tail:
            this->field2b4_14 |= overlaps;
            goto end;

        label10:
            lowerMode = modeA;
            lowerDz = dzA;
            upperTouch = touchB;
            lowerMask = maskA;
            upper = other;
            lower = this;
            upperDz = dzB;
            upperBlock = blockB;
            lowerBlock = blockA;
            lowerTouch = touchA;
            goto shared;

        label20:
            lowerMode = modeB;
            aLeft = bLeft;
            aRight = bRight;
            aTop = bTop;
            aBottom = bBottom;
            upperDz = dzA;
            upperBlock = blockA;
            lowerDz = dzB;
            upperTouch = touchA;
            lowerBlock = blockB;
            upper = this;
            lowerTouch = touchB;
            lowerMask = maskB;
            lower = other;
            maskB = maskA;
            fx32 tmp = zA;
            zA = zB;
            zB = tmp;
        shared:
            if ((lowerMask & 2) && (maskB & 4) && !(lowerMode == 1 && upperBlock && upper->func_ov004_020a41e4(lower, upperTouch, lowerTouch))) {
                vertHit = FALSE;

                if (lowerMode == 0) {
                    if (zA >= zB) {
                        lowLeft = aLeft;
                        lowRight = aRight;
                        lowTop = aTop;
                        lowBottom = aBottom;
                    } else if (sweepOverlapZ < lower->chrBoxHeight) {
                        lowLeft = FX_Div(FX_Mul(aLeft, sweepOverlapZ), lower->chrBoxHeight);
                        lowRight = FX_Div(FX_Mul(aRight, sweepOverlapZ), lower->chrBoxHeight);
                        lowTop = FX_Div(FX_Mul(aTop, sweepOverlapZ), lower->chrBoxHeight);
                        lowBottom = FX_Div(FX_Mul(aBottom, sweepOverlapZ), lower->chrBoxHeight);
                    } else {
                        lowLeft = lowRight = lowTop = lowBottom = 0;
                    }
                }

                if (lowerMode == 0 && upperDz < 0) {
                    if (upperBlock) {
                        fx16 angle = FX_Atan2((upper->posY + upper->chrBoxMidY) - (lower->posY + lower->chrBoxMidY), upper->posX - lower->posX);

                        if (lower->field27c > angle || lower->field288 <= angle) {
                            fx32 limit = lower->posX + lowLeft - upper->chrBoxRight;

                            if (upper->posX > limit) {
                                upper->posX = limit;
                                upper->field2f8_22 = 1;
                            }
                        } else if (lower->field280 > angle) {
                            fx32 limit = lower->chrBoxMidY + (lower->posY + lowTop) - upper->chrBoxBottom;

                            if (upper->posY > limit) {
                                upper->posY = limit;
                                upper->field2f8_22 = 1;
                            }
                        } else if (lower->field284 > angle) {
                            fx32 limit = lower->posX + lowRight - upper->chrBoxLeft;

                            if (upper->posX < limit) {
                                upper->posX = limit;
                                upper->field2f8_22 = 1;
                            }
                        } else {
                            fx32 limit = lower->chrBoxMidY + (lower->posY + lowBottom) - upper->chrBoxTop;

                            if (upper->posY < limit) {
                                upper->posY = limit;
                                upper->field2f8_22 = 1;
                            }
                        }
                    }
                } else if (!lower->field310_4 && !lower->airborne) {
                    if (!upper->field310_4 && !upper->airborne) {
                        if (lowerDz >= 0) {
                            if (upperDz == 0 || lowerDz <= upperDz) {
                                if (lower->posZ + lower->chrBoxHeight >= upper->posZ) {
                                    if (lowerBlock) {
                                        fx32 oldZ = lower->posZ;

                                        lower->posZ = upper->posZ - lower->chrBoxHeight;
                                        lower->altitude = lower->altitude - (oldZ - lower->posZ);
                                        lower->chrContact |= 0x10;
                                        lower->field2ac |= 1 << upper->id;
                                        lower->field2f8_22 = 1;
                                    }

                                    if (upperBlock) {
                                        if (lowerMode == 1 && lower->getChrType() != 8 && (upper->getChrType() != 6 || lower->getChrType() >= 3)) {
                                            upper->carrierId = lower->id;
                                        }

                                        upper->chrContact |= 0x20;
                                        upper->field2ac |= 1 << lower->id;
                                    }
                                }
                            } else {
                                if (upperBlock) {
                                    if (!upper->field2f8_13) {
                                        upper->posZ = lower->posZ + lower->chrBoxHeight;
                                        upper->altitude = lower->altitude + lower->chrBoxHeight;
                                    }

                                    if (lowerMode == 1 && lower->getChrType() != 8) {
                                        upper->carrierId = lower->id;
                                    }

                                    upper->chrContact |= 0x20;
                                    upper->field2ac |= 1 << lower->id;
                                }

                                if (lowerBlock) {
                                    if (upper->field2f8_13) {
                                        fx32 oldZ = lower->posZ;

                                        lower->posZ = upper->posZ - lower->chrBoxHeight;
                                        lower->altitude = lower->altitude - (oldZ - lower->posZ);
                                    }

                                    lower->chrContact |= 0x10;
                                    lower->field2ac |= 1 << upper->id;
                                }
                            }

                            vertHit = TRUE;
                        } else {
                            if (upperBlock) {
                                if (!upper->field2f8_13) {
                                    upper->posZ = lower->posZ + lower->chrBoxHeight;
                                    upper->altitude = lower->altitude + lower->chrBoxHeight;
                                    upper->field2f8_22 = 1;
                                }

                                upper->chrContact |= 0x20;
                                upper->field2ac |= 1 << lower->id;
                            }

                            if (lowerBlock) {
                                if (upper->field2f8_13) {
                                    fx32 oldZ = lower->posZ;

                                    lower->posZ = upper->posZ - lower->chrBoxHeight;
                                    lower->altitude = lower->altitude - (oldZ - lower->posZ);
                                    lower->field2f8_22 = 1;
                                }

                                lower->chrContact |= 0x10;
                                lower->field2ac |= 1 << upper->id;
                            }

                            vertHit = TRUE;
                        }
                    } else if (upperDz >= 0) {
                        if (upperDz <= lowerDz) {
                            if (upperBlock) {
                                fx32 lowerTop = lower->posZ + lower->chrBoxHeight;

                                if (this == upper && (this->field2f8_13 || this->field2b0_4)) {
                                    fx32 push = lowerDz - upperDz;

                                    for (clFieldChr * it = (clFieldChr *)((clField *)this->field)->fieldd8; it != NULL; it = (clFieldChr *)it->field08) {
                                        if (upper == it) {
                                            continue;
                                        }

                                        if (lower == it || (it->carrierId == lower->id && (BOOL)(it->field246_0b == 3) == FALSE && it->active)) {
                                            it->posZ -= push;
                                            it->altitude -= push;
                                        }
                                    }

                                    lower->velZ -= push;

                                    if (lower->airborne && lower->jumpVel > 0) {
                                        lower->jumpVel = -lower->jumpVel;
                                    }
                                } else if (upper->posZ < lowerTop) {
                                    upper->posZ = lowerTop;
                                    upper->altitude = lower->altitude + lower->chrBoxHeight;
                                }

                                if (lowerMode == 1 && lower->getChrType() != 8 && lowerDz >= upper->jumpVel) {
                                    upper->endJump();
                                    upper->carrierId = lower->id;
                                }

                                upper->chrContact |= 0x20;
                                upper->field2ac |= 1 << lower->id;
                            }

                            if (lowerBlock) {
                                lower->chrContact |= 0x10;
                                lower->field2ac |= 1 << upper->id;
                            }

                            vertHit = TRUE;
                        }
                    } else {
                        if (upperBlock) {
                            if (!upper->field2f8_13) {
                                upper->posZ = lower->posZ + lower->chrBoxHeight;
                                upper->altitude = lower->altitude + lower->chrBoxHeight;
                                upper->field2f8_22 = 1;
                            }

                            if (lowerMode == 1 && lower->getChrType() != 8) {
                                upper->endJump();
                                upper->carrierId = lower->id;
                            }

                            upper->chrContact |= 0x20;
                            upper->field2ac |= 1 << lower->id;
                        }

                        if (lowerBlock) {
                            if (upper->field2f8_13) {
                                fx32 oldZ = lower->posZ;

                                lower->posZ = upper->posZ - lower->chrBoxHeight;
                                lower->altitude = lower->altitude - (oldZ - lower->posZ);
                                lower->field2f8_22 = 1;
                            }

                            lower->chrContact |= 0x10;
                            lower->field2ac |= 1 << upper->id;
                        }

                        vertHit = TRUE;
                    }
                } else if (!upper->field310_4 && !upper->airborne) {
                    if (upperDz >= 0) {
                        if (upperDz <= lowerDz) {
                            if (lowerBlock) {
                                fx32 oldZ = lower->posZ;

                                lower->posZ = upper->posZ - lower->chrBoxHeight;
                                lower->altitude = lower->altitude - (oldZ - lower->posZ);

                                if (lower->jumpVel > 0) {
                                    lower->jumpVel = -lower->jumpVel;
                                }

                                lower->chrContact |= 0x10;
                                lower->field2ac |= 1 << upper->id;
                                lower->field2f8_22 = 1;
                            }

                            if (upperBlock) {
                                upper->chrContact |= 0x20;
                                upper->field2ac |= 1 << lower->id;
                            }

                            vertHit = TRUE;
                        }
                    } else {
                        if (lower->id != upper->prevCarrierId && lower->id != upper->carrierId) {
                            if (upperBlock) {
                                upper->posZ = lower->posZ + lower->chrBoxHeight;
                                upper->altitude = lower->altitude + lower->chrBoxHeight;
                                upper->field2f8_22 = 1;

                                if (lowerMode == 1 && lower->getChrType() != 8) {
                                    upper->endJump();
                                }
                            }

                            vertHit = TRUE;
                        }

                        if (upperBlock) {
                            if (lowerMode == 1 && lower->getChrType() != 8) {
                                upper->carrierId = lower->id;
                            }

                            upper->chrContact |= 0x20;
                            upper->field2ac |= 1 << lower->id;
                        }

                        if (lowerBlock) {
                            lower->chrContact |= 0x10;
                            lower->field2ac |= 1 << upper->id;
                        }
                    }
                } else if (upperDz >= 0) {
                    if (upperDz <= lowerDz) {
                        if (lower->id != upper->prevCarrierId && lower->id != upper->carrierId) {
                            if (upperBlock && this->posZ < lower->posZ + lower->chrBoxHeight) {
                                upper->posZ = lower->posZ + lower->chrBoxHeight;
                                upper->altitude = lower->altitude + lower->chrBoxHeight;
                                upper->field2f8_22 = 1;
                            }

                            vertHit = TRUE;
                        }

                        if (upperBlock) {
                            if (lowerMode == 1 && lower->getChrType() != 8) {
                                upper->carrierId = lower->id;
                            }

                            upper->chrContact |= 0x20;
                            upper->field2ac |= 1 << lower->id;
                        }

                        if (lowerBlock) {
                            lower->chrContact |= 0x10;
                            lower->field2ac |= 1 << upper->id;
                        }
                    }
                } else {
                    if (lower->id != upper->prevCarrierId && lower->id != upper->carrierId) {
                        if (upperBlock) {
                            upper->posZ = lower->posZ + lower->chrBoxHeight;
                            upper->altitude = lower->altitude + lower->chrBoxHeight;
                            upper->field2f8_22 = 1;

                            if (lowerMode == 1 && lower->getChrType() != 8) {
                                upper->endJump();
                            }
                        }

                        vertHit = TRUE;
                    }

                    if (upperBlock) {
                        if (lowerMode == 1 && lower->getChrType() != 8) {
                            upper->endJump();
                            upper->carrierId = lower->id;
                        }

                        upper->chrContact |= 0x20;
                        upper->field2ac |= 1 << lower->id;
                    }

                    if (lowerBlock) {
                        lower->chrContact |= 0x10;
                        lower->field2ac |= 1 << upper->id;
                    }
                }

                if (vertHit) {
                    if (upperTouch) {
                        if (upper->field3b8 == NULL || (lower->field310_5 == 0 && upper->field3bc != lower) || (lower->field310_5 == 5 && (upper->field3bc != lower || upper->field22c != upper->field22e))) {
                            upper->field3b8 = lower;
                            upper->field2b0_6 = 0x20;
                        }
                    }

                    if (lowerTouch) {
                        if (lower->field3b8 == NULL || (upper->field310_5 == 0 && lower->field3bc != upper) || (upper->field310_5 == 5 && (lower->field3bc != upper || lower->field22c != lower->field22e))) {
                            lower->field3b8 = upper;
                            lower->field2b0_6 = 0x10;
                        }
                    }
                }

                if (upper->carrierId == lower->id) {
                    upper->field3a8 = lower;

                    if (lower->field310_31 && (upper->shadowSize == 1 || upper->shadowSize == 2 || lower->getChrType() == 4) && !lower->field246_4 &&
                        upper->posX <= lower->posX + lower->chrBoxRight && upper->posX >= lower->posX + lower->chrBoxLeft &&
                        upper->posY <= lower->posY + lower->chrBoxBottom && upper->posY >= lower->posY + lower->chrBoxTop) {
                        upper->chrBelow = lower;
                    }
                }
            }

            goto tail;
        } else if ((maskA & maskB) == 7) {
            if (this->field2b4_13 && this->prevChrContact != 0xf) {
                u32 sideA;
                u32 sideB;

                if (prevOverlapX <= prevOverlapY) {
                    fx32 pushX = overlapDepth(this->posX + this->chrBoxRight, other->posX + other->chrBoxLeft, other->posX + other->chrBoxRight, this->posX + this->chrBoxLeft);

                    if (this->prevX >= other->prevX) {
                        sideA = 8;
                        sideB = 2;
                    } else {
                        pushX = -pushX;
                        sideA = 2;
                        sideB = 8;
                    }

                    if (blockA) {
                        this->chrContact |= sideA;
                        this->field2ac |= 1 << other->id;
                        this->posX += pushX;
                        this->field2f8_22 = 1;
                    }
                } else {
                    fx32 pushY = overlapDepth(this->posY + this->chrBoxBottom, other->posY + other->chrBoxTop, other->posY + other->chrBoxBottom, this->posY + this->chrBoxTop);

                    if (this->prevY >= other->prevY) {
                        sideA = 1;
                        sideB = 4;
                    } else {
                        pushY = -pushY;
                        sideA = 4;
                        sideB = 1;
                    }

                    if (blockA) {
                        this->chrContact |= sideA;
                        this->field2ac |= 1 << other->id;
                        this->posY += pushY;
                        this->field2f8_22 = 1;
                    }
                }

                if (blockB) {
                    other->chrContact |= sideB;
                    other->field2ac |= 1 << this->id;
                }

                if (touchA) {
                    this->field2b0_6 |= sideA;
                    this->field3b8 = other;
                }

                if (touchB) {
                    other->field2b0_6 |= sideB;
                    other->field3b8 = this;
                }
            } else {
                if (blockA) {
                    this->chrContact |= 0xf;
                    this->field2ac |= 1 << other->id;
                }

                if (blockB) {
                    other->chrContact |= 0xf;
                    other->field2ac |= 1 << this->id;
                }

                if (blockA && !blockB) {
                    this->posX = this->prevX;
                    this->posY = this->prevY;
                }

                if (touchA) {
                    this->field2b0_6 |= 0xf;
                    this->field3b8 = other;
                }

                if (touchB) {
                    other->field2b0_6 |= 0xf;
                    other->field3b8 = this;
                }
            }
        }

    end:
        if (this->field3b8 == other && this->getChrType() != 8 &&
            (this->getChrType() != 0 || other->getChrType() != 6 || this->field22c != 9)) {
            if ((this->getChrType() < 3 && other->field314b == -1) || (BOOL)(other->field246_0b == 3) != FALSE || (other->getChrType() != 5 && this->field2a8_21)) {
                this->field3b8 = NULL;
                this->field2b0_6 = 0;
            } else {
                this->field2b0_6 = this->field2b0_12 & other->field2b0_18 & other->field2b0_24 & this->field2b0_6;

                if (this->field2b0_6 == 0) {
                    this->field3b8 = NULL;
                    this->field2b0_6 = 0;
                }
            }
        }

        if (other->field3b8 == this) {
            if ((other->getChrType() < 3 && this->field314b == -1) || (BOOL)(this->field246_0b == 3) != FALSE || (this->getChrType() != 5 && other->field2a8_21)) {
                other->field3b8 = NULL;
                other->field2b0_6 = 0;
            } else {
                other->field2b0_6 = other->field2b0_12 & this->field2b0_18 & this->field2b0_24 & other->field2b0_6;

                if (other->field2b0_6 == 0) {
                    other->field3b8 = NULL;
                    other->field2b0_6 = 0;
                }
            }
        }
    }

    this->field2b4_13 = 0;
}

// MATCHED 100%
void clFieldChr::collideWithMap() {
    if (((clField *)this->field)->mapPolys != NULL) {
        fx32 corners[2][4];
        corners[0][0] = corners[0][1] = this->posX + this->mapBoxLeft;
        corners[0][3] = corners[0][2] = this->posX + this->mapBoxRight;
        corners[1][0] = corners[1][3] = this->posY + this->mapBoxTop;
        corners[1][1] = corners[1][2] = this->posY + this->mapBoxBottom;

        fx32 saved;
        if (this->collideWallsOn && this->needPushOut) {
            saved = this->posX;
            fx32 beforeY = this->posY;
            this->pushOutOfWalls(corners, 16);
            this->prevX += this->posX - saved;
            this->prevY += this->posY - beforeY;
        }

        this->needPushOut = 0;
        this->wallAttrs = 0;

        if (this->forceWalls || (this->collideWallsOn && (this->posX != this->prevX || this->posY != this->prevY))) {
            this->collideWalls(corners);
            this->collideWallCorners(corners);
        }

        u32 oldFell = this->fell;
        saved = this->posZ;
        fx32 oldJumpStartZ = this->jumpStartZ;

        if (this->forceGround || (this->collideGroundOn && (this->posX != this->prevX || this->posY != this->prevY || saved != this->prevZ || (this->altitude != 0 && this->field310_4)))) {
            this->updateGround(corners, this->forceGround);
        } else {
            this->groundPoly = this->prevGroundPoly;
        }

        if (this->collideWallsOn && (this->field2f8_7 || this->needPushOut)) {
            fx32 oldX = this->posX;
            fx32 oldY = this->posY;
            this->pushOutOfWalls(corners, 8);
            this->prevX += this->posX - oldX;
            this->prevY += this->posY - oldY;

            if ((this->posX != oldX || this->posY != oldY) && this->prevAirborne && (this->mapContact & MAP_CONTACT_LANDED)) {
                this->mapContact &= ~MAP_CONTACT_LANDED;

                this->posZ = saved;
    
                this->airborne = 1;
                this->fell = oldFell;

                this->jumpStartZ = oldJumpStartZ;

                this->resolveGround(corners, 0, this->forceGround);
            }
        }

        this->needPushOut = 0;
    } else {
        if (this->forceGround || this->collideGroundOn) {
            this->resolveGround(NULL, 0, this->forceGround);
        }
    }

    this->forceWalls = this->forceGround = 0;
}

// MATCHED 100%
void clFieldChr::updateGround(fx32 corners[2][4], u32 force) {
    this->resolveGround(corners, 0, force);
}

// MATCHED 100%
void clFieldChr::collideWithMapSide() {
    if (((clField *)this->field)->mapPolys != NULL) {
        if (this->collideWallsOn && this->needPushOut) {
            fx32 beforeX = this->posX;
            this->pushOutOfWallsSide(beforeX + this->mapBoxLeft, beforeX + this->mapBoxRight);
            this->prevX += this->posX - beforeX;
        }

        this->needPushOut = 0;
        this->wallAttrs = 0;

        if (this->forceWalls || this->collideWallsOn) {
            if (this->posY != this->prevY) {
                this->mapContact |= (this->posY < this->prevY) ? MAP_CONTACT_TOP : MAP_CONTACT_BOTTOM;
                this->wallHitX = this->prevX;
                this->wallHitY = this->prevY;
                if (this->resolveOn) {
                    this->posY = this->prevY;
                }
            }
        }

        if (this->forceWalls || (this->collideWallsOn && this->posX != this->prevX)) {
            this->collideWallsSide();
        }

        u32 oldFell = this->fell;
        fx32 oldJumpStartZ;
        fx32 oldZ = this->posZ;
        oldJumpStartZ = this->jumpStartZ;

        if (this->forceGround || (this->collideGroundOn && (this->posX != this->prevX || oldZ != this->prevZ || (this->altitude != 0 && this->field310_4)))) {
            this->updateGroundSide(this->posX + this->mapBoxLeft, this->posX + this->mapBoxRight, this->forceGround);
        } else {
            this->groundPoly = this->prevGroundPoly;
        }

        if (this->collideWallsOn && (this->field2f8_7 || this->needPushOut)) {
            fx32 oldX = this->posX;
            this->pushOutOfWallsSide(oldX + this->mapBoxLeft, oldX + this->mapBoxRight);
            this->prevX += this->posX - oldX;

            if (this->posX != oldX && this->prevAirborne && (this->mapContact & MAP_CONTACT_LANDED)) {
                this->mapContact &= ~MAP_CONTACT_LANDED;
                this->posZ = oldZ;
                this->airborne = 1;
                this->fell = oldFell;
                this->jumpStartZ = oldJumpStartZ;
                this->resolveGroundSide(this->posX + this->mapBoxLeft, this->posX + this->mapBoxRight, 0x80000000, 0x80000000, this->forceGround);
            }
        }

        this->needPushOut = 0;
    }

    this->forceWalls = this->forceGround = 0;
}

// MATCHED 100%
void clFieldChr::updateGroundSide(fx32 left, fx32 right, u32 force) {
    this->resolveGroundSide(left, right, 0x80000000, 0x80000000, force);
}

// MATCHED 100%
u32 clFieldChr::getOverlapAxes(clFieldChr * other) {
    fx32 otherMax, otherMin, depth, thisMin;
    u32 axes = 0;

    otherMax = other->posX + other->chrBoxRight;
    otherMin = other->posX + other->chrBoxLeft;
    depth = this->posX + this->chrBoxRight;
    thisMin = this->posX + this->chrBoxLeft;
    depth -= otherMin;
    otherMax -= thisMin;
    if (depth > otherMax) {
        depth = otherMax;
    }
    if (depth > 0) {
        axes |= 1;
    }

    otherMax = other->posY + other->chrBoxBottom;
    otherMin = other->posY + other->chrBoxTop;
    depth = this->posY + this->chrBoxBottom;
    thisMin = this->posY + this->chrBoxTop;
    depth -= otherMin;
    otherMax -= thisMin;
    if (depth > otherMax) {
        depth = otherMax;
    }
    if (depth > 0) {
        axes |= 2;
    }

    otherMax = other->posZ + other->chrBoxHeight;
    otherMin = other->posZ;
    depth = this->posZ + this->chrBoxHeight;
    thisMin = this->posZ;
    depth -= otherMin;
    otherMax -= thisMin;
    if (depth > otherMax) {
        depth = otherMax;
    }
    if (depth >= 0) {
        axes |= 4;
    }

    return axes;
}

// MATCHED 100%
void clFieldChr::setBasePriority(u8 prio0, u8 prio1, u8 prio2, s8 prio3) {
    if (prio0 == -1) {
        this->mapPriority0 = 1;
    } else {
        this->mapPriority0 = 0;
        this->cellAnime->basePriority[0] = prio0;
    }

    if (prio1 == -1) {
        this->mapPriority1 = 1;
    } else {
        this->mapPriority1 = 0;
        this->cellAnime->basePriority[1] = prio1;
    }

    if (prio2 == -1) {
        this->mapPriority2 = 1;
    } else {
        this->mapPriority2 = 0;
        this->cellAnime->basePriority[2] = prio2;
    }

    if (prio3 == -1) {
        this->mapPriority3 = 1;
    } else {
        this->mapPriority3 = 0;
        this->cellAnime->basePriority[3] = prio3;
    }
}

// MATCHED 100%
void clFieldChr::updateMapPriority(u32 defaultPrio) {
    if (this->visible && this->field2aa_0 != 0) {
        s32 best[5];
        cpu_fill32(best, -1, sizeof(best));

        FieldMapPrioZone * zone = ((clField *)this->field)->prioZones;
        if (zone != NULL) {
            fx32 bandLo;
            fx32 bandHi;

            fx32 left = this->posX + this->boundsLeft;
            fx32 right = this->posX + this->boundsRight;
            fx32 top = this->posY + this->boundsTop;
            fx32 bottom = this->posY + this->boundsBottom;
            int z0 = this->posZ;
            int z1 = z0 + (16 << FX32_SHIFT);
            int z2 = z1 + (16 << FX32_SHIFT);
            int z3 = z2 + (16 << FX32_SHIFT);

            while (TRUE) {
                if (right > zone->minX && left < zone->maxX && bottom >= zone->minY && top < zone->maxY) {
                    fx32 depth = bottom - zone->minY;
                    u8 flagBit = zone->field00_11 << 7;
                    bandLo = zone->baseZ;
                    bandHi = bandLo + depth;
                    s32 value = flagBit | zone->priority;

                    s32 v0 = (this->mapPriority0 && z0 >= bandLo && z0 <= bandHi) ? value : best[0];
                    s32 v1 = (this->mapPriority1 && z1 >= bandLo && z1 <= bandHi) ? value : best[1];
                    s32 v2 = (this->mapPriority2 && z2 >= bandLo && z2 <= bandHi) ? value : best[2];
                    s32 v3 = (this->mapPriority3 && z3 >= bandLo && z3 <= bandHi) ? value : best[3];

                    FieldMapPrioStep * step = zone->steps;
                    s32 i = 0;
                    while (i < 4) {
                        s32 stepHeight = step->height;
                        if (stepHeight == 0) {
                            break;
                        }

                        bandLo += stepHeight;
                        bandHi += stepHeight;

                        s32 stepValue = flagBit | step->priority;
                        if (this->mapPriority0 && z0 >= bandLo && z0 <= bandHi) {
                            v0 = stepValue;
                        }
                        if (this->mapPriority1 && z1 >= bandLo && z1 <= bandHi) {
                            v1 = stepValue;
                        }
                        if (this->mapPriority2 && z2 >= bandLo && z2 <= bandHi) {
                            v2 = stepValue;
                        }
                        if (this->mapPriority3 && z3 >= bandLo && z3 <= bandHi) {
                            v3 = stepValue;
                        }

                        i++;
                        step++;
                    }

                    if (this->mapPriority0 && best[0] < v0) {
                        best[0] = v0;
                    }
                    if (this->mapPriority1 && best[1] < v1) {
                        best[1] = v1;
                    }
                    if (this->mapPriority2 && best[2] < v2) {
                        best[2] = v2;
                    }
                    if (this->mapPriority3 && best[3] < v3) {
                        best[3] = v3;
                    }
                }

                if (zone->last) {
                    break;
                }
                zone++;
            }
        }

        this->cellAnime->fieldc0_0 = 0;

        if (this->mapPriority0) {
            if (best[0] != -1) {
                this->cellAnime->basePriority[0] = best[0] & 3;
                this->cellAnime->fieldc0_0b = (best[0] >> 7) & 1;
            } else {
                this->cellAnime->basePriority[0] = defaultPrio;
            }
        }

        if (this->mapPriority1) {
            if (best[1] != -1) {
                this->cellAnime->basePriority[1] = best[1] & 3;
                this->cellAnime->fieldc0_1 = (best[1] >> 7) & 1;
            } else {
                this->cellAnime->basePriority[1] = defaultPrio;
            }
        }

        if (this->mapPriority2) {
            if (best[2] != -1) {
                this->cellAnime->basePriority[2] = best[2] & 3;
                this->cellAnime->fieldc0_2 = (best[2] >> 7) & 1;
            } else {
                this->cellAnime->basePriority[2] = defaultPrio;
            }
        }

        if (this->mapPriority0) {
            if (best[3] != -1) {
                this->cellAnime->basePriority[3] = best[3] & 3;
                this->cellAnime->fieldc0_3 = (best[3] >> 7) & 1;
            } else {
                this->cellAnime->basePriority[3] = defaultPrio;
            }
        }
    }
}

// MATCHED 100% -- NOTE: Source bug with two uninitialized variables ??
void clFieldChr::fixDrawOrder(clFieldChr * first) {
    s32 rxa;
    s32 rxb;

    if (this->cellAnime->state != 0 && this->cellAnime->visible && !this->offScreen && (!this->field310_10 || this->field2aa_0 != 0)) {
        fx32 top = this->posY + this->boundsTop - this->boundsHeight;
        fx32 bottom = this->posY + this->boundsBottom;
        fx32 topZ = this->posZ + this->boundsHeight;
        s16 scrLeft = this->screenX + (this->boundsLeft >> FX32_SHIFT);
        s16 scrRight = this->screenX + (this->boundsRight >> FX32_SHIFT);
        s16 scrBottom = this->screenY + (this->boundsBottom >> FX32_SHIFT);
        s16 scrTop = scrBottom - (this->boundsHeight >> FX32_SHIFT) + (this->boundsTop >> FX32_SHIFT);

        while (first != NULL) {
            if (this->id != first->id && first->cellAnime->state != 0 && first->cellAnime->visible && !first->offScreen && (!first->field310_10 || first->field2aa_0 != 0)) {
                s16 otherLeft = first->screenX + (first->boundsLeft >> FX32_SHIFT);
                s16 otherBottom = first->screenY + (first->boundsBottom >> FX32_SHIFT);
                s16 otherTop = otherBottom - (first->boundsHeight >> FX32_SHIFT) + (first->boundsTop >> FX32_SHIFT);
                s16 otherRight = first->screenX + (first->boundsRight >> FX32_SHIFT);

                if (scrLeft <= otherRight && scrRight >= otherLeft && !(scrTop > otherBottom && scrTop > rxa) && !(scrBottom < otherTop && rxb < otherTop) && !this->field310_10 && !first->field310_10 
                    && this->cellAnime->ofsZ_28 == first->cellAnime->ofsZ_28 && top < first->posY + first->boundsBottom && bottom > first->posY + first->boundsTop - first->boundsHeight && scrTop <= otherBottom) {
                    if (this->cellAnime->ofsZ < first->cellAnime->ofsZ) {
                        if (topZ <= first->posZ) {
                            first->cellAnime->ofsZ = this->cellAnime->ofsZ + ((this->posY + this->boundsTop - first->posY) >> FX32_SHIFT) - 0x40;
                        }
                    } else if (this->cellAnime->ofsZ > first->cellAnime->ofsZ) {
                        if (this->posZ >= first->posZ + first->boundsHeight) {
                            this->cellAnime->ofsZ = first->cellAnime->ofsZ + ((first->posY + first->boundsTop - this->posY) >> FX32_SHIFT) - 0x40;
                        }
                    }
                }
            }

            first = (clFieldChr *)first->field0c;
        }
    }
}

// MATCHED 100%
void clFieldChr::updateMoveState() {
    this->moveState = (!this->airborne || this->posZ == this->prevZ) ? ((this->velX != 0 || this->velY != 0) ? MOVE_STATE_MOVING : MOVE_STATE_IDLE) : (this->posZ < this->prevZ) ? MOVE_STATE_FALLING : MOVE_STATE_RISING;
}

// MATCHED 100%
void clFieldChr::savePrevState() {
    this->clFieldChrPrim::savePrevState();

    this->prevZ = this->posZ;

    this->prevAltitude = this->altitude;

    this->prevAirborne = this->airborne;

    this->prevCarrierId = this->carrierId;
    this->carrierId = -1;

    this->field2b4_15 = this->field2b4_14;
    this->field2b4_14 = 0;

    this->field2ac = 0;

    this->field3ac = this->field3a8;
    this->field3a8 = NULL;

    this->prevChrBelow = this->chrBelow;
    this->chrBelow = NULL;

    this->field3bc = this->field3b8;
    this->field3b8 = NULL;

    this->prevChrContact = this->chrContact;
    this->chrContact = 0;

    this->field2b4_6 = this->field2b0_6;
    this->field2b0_6 = 0;

    this->prevMapContact = this->mapContact;
    this->mapContact = 0;

    this->prevGroundPoly = this->groundPoly;
    this->groundPoly = NULL;

    this->velZ = 0;

    this->prevShadowDist = this->shadowDist;
}

// MATCHED 100%
void clFieldChr::setPos(fx32 x, fx32 y, fx32 z) {
    this->posX = this->prevX = x;

    this->posY = this->prevY = y;

    this->posZ = this->prevZ = z;

    this->altitude = this->prevAltitude = 0;

    this->prevCarrierId = this->carrierId = -1;

    this->field3a8 = NULL;
    this->field3ac = NULL;

    if (((clField *)this->field)->field1594 == this->id && !this->screen) {
        this->calcScreenPos();
    }

    this->forceGround = 1;
}

// MATCHED 100%
void clFieldChr::addVelocity(fx32 dx, fx32 dy, u32 dz) {
    this->velZ += dz;
    this->clFieldChrPrim::addVelocity(dx, dy);
}

// MATCHED 100%
BOOL clFieldChr::startMove(u32 relative, fx32 x, fx32 y, fx32 z, fx32 speed, fx32 accel, fx32 maxSpeed, fx32 decel, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    fx32 dx;
    fx32 dy;
    fx32 dz;
    if (relative == 1) {
        dx = x;
        dy = y;
        dz = z;
        x += this->posX;
        y += this->posY;
        z += this->posZ;
    } else {
        dx = x - this->posX;
        dy = y - this->posY;
        dz = z - this->posZ;
    }

    move->axisX = (dx != 0);
    move->axisY = (dy != 0);
    move->axisZ = (!this->field310_4 && dz != 0);

    if ((move->axes & 7) == 0) {
        return FALSE;
    }

    move->paused = 0;
    move->timed = 0;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = stopOnChrContact;
    move->stopOnMapContact = stopOnMapContact;

    move->startX = this->posX;
    move->startY = this->posY;
    move->startZ = this->posZ;
    move->targetX = x;
    move->targetY = y;
    move->targetZ = z;
    move->targetChr = NULL;

    move->angle = FX_Atan2Idx(dy, dx) + 0x4000;

    if (speed != 0) {
        move->speed = speed;
        move->accel = accel;
        move->maxSpeed = maxSpeed;
        move->decel = decel;
    } else {
        speed = this->moveSpeed;

        move->speed = speed;
        move->accel = this->moveAccel;
        move->maxSpeed = this->moveMaxSpeed;
        move->decel = this->moveDecel;
    }

    if (!this->field310_4) {
        move->pitch = FX_Atan2Idx(FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy)), dz) + 0x4000;

        clampVecLength3D(dx, dy, dz, speed, &move->stepX, &move->stepY, &move->stepZ);
        
        if (move->stepZ == 0) {
            move->stepZ = dz;
        }
    } else {
        clampVecLength2D(dx, dy, speed, &move->stepX, &move->stepY);

        move->stepZ = 0;
    }

    if (move->stepX == 0) {
        move->stepX = dx;
    }
    if (move->stepY == 0) {
        move->stepY = dy;
    }

    move->frame = 0;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChr::startMoveToChr(clFieldChr * target, fx32 ofsX, fx32 ofsY, fx32 ofsZ, fx32 speed, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    move->axisX = (this->posX != target->posX + ofsX);
    move->axisY = (this->posY != target->posY + ofsY);
    move->axisZ = (!this->field310_4 && this->posZ != target->posZ + ofsZ);

    if ((move->axes & 7) == 0) {
        return FALSE;
    }

    move->paused = 0;
    move->timed = 0;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = stopOnChrContact;
    move->stopOnMapContact = stopOnMapContact;

    move->startX = this->posX;
    move->startY = this->posY;
    move->startZ = this->posZ;

    move->targetX = ofsX;
    move->targetY = ofsY;
    move->targetZ = ofsZ;
    move->targetChr = target;

    move->frame = 0;

    if (speed != 0) {
        move->maxSpeed = speed;
        move->speed = speed;
        move->decel = 0;
        move->accel = 0;
    } else {
        move->speed = this->moveSpeed;
        move->accel = this->moveAccel;
        move->maxSpeed = this->moveMaxSpeed;
        move->decel = this->moveDecel;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChr::startMoveTimed(u32 relative, fx32 x, fx32 y, fx32 z, fx32 frames, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    fx32 dx;
    fx32 dy;
    fx32 dz;
    if (relative == 1) {
        dx = x;
        dy = y;
        dz = z;
        x += this->posX;
        y += this->posY;
        z += this->posZ;
    } else {
        dx = x - this->posX;
        dy = y - this->posY;
        dz = z - this->posZ;
    }

    move->axes = 7;
    move->paused = 0;
    move->timed = 1;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = stopOnChrContact;
    move->stopOnMapContact = stopOnMapContact;

    move->startX = this->posX;
    move->startY = this->posY;
    move->startZ = this->posZ;
    move->targetX = x;
    move->targetY = y;
    move->targetZ = z;
    move->targetChr = NULL;
    move->frames = frames;

    move->angle = FX_Atan2Idx(dy, dx) + 0x4000;

    if (!this->field310_4) {
        move->pitch = FX_Atan2Idx(FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy)), dz) + 0x4000;
        move->stepZ = dz / frames;
    } else {
        move->stepZ = 0;
    }

    move->stepX = dx / frames;
    move->stepY = dy / frames;

    move->frame = 0;

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChr::startMoveToChrTimed(clFieldChr * target, fx32 ofsX, fx32 ofsY, fx32 ofsZ, fx32 frames, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrMove * move) {
    move->axisX = (this->posX != target->posX + ofsX);
    move->axisY = (this->posY != target->posY + ofsY);
    move->axisZ = (!this->field310_4 && this->posZ != target->posZ + ofsZ);

    if ((move->axes & 7) == 0) {
        return FALSE;
    }

    move->axes = 7;
    move->paused = 0;
    move->timed = 1;
    move->stopAtTarget = stopAtTarget;
    move->braking = 0;
    move->useVelocity = useVelocity;
    move->stopOnChrContact = stopOnChrContact;
    move->stopOnMapContact = stopOnMapContact;

    move->startX = this->posX;
    move->startY = this->posY;
    move->startZ = this->posZ;

    move->targetX = ofsX;
    move->targetY = ofsY;
    move->targetZ = ofsZ;
    move->targetChr = target;

    move->frame = 0;

    move->frames = frames;

    return TRUE;
}

// MATCHED 100%
void clFieldChr::endMove(BOOL snap, FieldChrMove * move) {
    if (move->axes != 0) {
        move->axes = 0;

        if (snap) {
            if (move->targetChr != NULL) {
                this->posX = move->targetChr->posX + move->targetX;
                this->posY = move->targetChr->posY + move->targetY;

                if (!this->field310_4) {
                    this->posZ = ((clFieldChr *)move->targetChr)->posZ + move->targetZ;
                }
            } else {
                this->posX = move->targetX;
                this->posY = move->targetY;

                if (!this->field310_4) {
                    this->posZ = move->targetZ;
                }
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::stepMove(FieldChrMove * move) {
    FieldChrMove tmpMove;
    fx32 ofsY;
    fx32 ofsX;
    fx32 chrY;
    fx32 chrX;
    fx32 targetZ;

    if (move->axes != 0 && move->paused == 0) {
        clFieldChr * target = (clFieldChr *)move->targetChr;
        if (target != NULL) {
            chrX = target->posX;
            ofsX = move->targetX;
            chrY = target->posY;
            ofsY = move->targetY;
            targetZ = target->posZ + move->targetZ;
            tmpMove.axes = 0;

            if (move->timed == 0) {
                this->startMove(0, chrX + ofsX, chrY + ofsY, targetZ, move->speed, move->accel, move->maxSpeed, move->decel, move->stopOnChrContact, move->stopOnMapContact, move->stopAtTarget, move->useVelocity, &tmpMove);
            } else {
                s32 framesLeft = move->frames - move->frame;
                if (framesLeft <= 0) {
                    framesLeft = 1;
                }

                this->startMoveTimed(0, chrX + ofsX, chrY + ofsY, targetZ, framesLeft, move->stopOnChrContact, move->stopOnMapContact, move->stopAtTarget, move->useVelocity, &tmpMove);
            }

            this->stepMove(&tmpMove);
        } else {
            if (move->timed == 0 && move->braking != 0) {
                move->speed += move->decel;
                if (move->speed < -move->decel) {
                    move->speed = -move->decel;
                }

                if (this->field310_4) {
                    clampVecLength2D(move->targetX - this->posX, move->targetY - this->posY, move->speed, &move->stepX, &move->stepY);
                } else {
                    clampVecLength3D(move->targetX - this->posX, move->targetY - this->posY, move->targetZ - this->posZ, move->speed, &move->stepX, &move->stepY, &move->stepZ);
                }
            }

            if (move->useVelocity) {
                this->addVelocity(move->stepX, move->stepY, move->stepZ);
            } else {
                this->posX += move->stepX;
                this->posY += move->stepY;
                this->posZ += move->stepZ;
                this->altitude += move->stepZ;
            }

            if (move->timed == 0 && move->braking == 0 && move->accel > 0 && move->speed < move->maxSpeed) {
                move->speed += move->accel;
                if (move->speed > move->maxSpeed) {
                    move->speed = move->maxSpeed;
                }

                if (this->field310_4) {
                    clampVecLength2D(move->targetX - this->posX, move->targetY - this->posY, move->speed, &move->stepX, &move->stepY);
                } else {
                    clampVecLength3D(move->targetX - this->posX, move->targetY - this->posY, move->targetZ - this->posZ, move->speed, &move->stepX, &move->stepY, &move->stepZ);
                }
            }
        }

        move->frame++;
    }
}

// MATCHED 100%
void clFieldChr::checkMoveEnd(FieldChrMove * move) {
    if (move->axes != 0 && move->stopAtTarget && move->paused == 0) {
        clFieldChr * target = (clFieldChr *)move->targetChr;
        if (target != NULL) {
            if (move->timed == 0) {
                fx32 targetX = target->posX + move->targetX;
                if ((targetX <= this->prevX && targetX > this->posX) || (targetX >= this->prevX && targetX < this->posX)) {
                    this->posX = targetX;
                }

                fx32 targetY = target->posY + move->targetY;
                if ((targetY <= this->prevY && targetY > this->posY) || (targetY >= this->prevY && targetY < this->posY)) {
                    this->posY = targetY;
                }

                fx32 targetZ;
                if (!this->field310_4) {
                    targetZ = target->posZ + move->targetZ;
                    if ((targetZ <= this->prevZ && targetZ > this->posZ) || (targetZ >= this->prevZ && targetZ < this->posZ)) {
                        this->posZ = targetZ;
                    }
                } else {
                    targetZ = this->posZ;
                }

                move->axes = (this->posX != targetX || this->posY != targetY || this->posZ != targetZ);
            } else if (move->frame >= move->frames) {
                this->posX = target->posX + move->targetX;
                this->posY = target->posY + move->targetY;
                if (!this->field310_4) {
                    this->posZ = target->posZ + move->targetZ;
                }
                move->axes = 0;
            }
        } else if (move->timed == 0) {
            if (move->axisX) {
                fx32 targetX = move->targetX;
                if ((move->startX > targetX && this->posX <= targetX) || (move->startX < targetX && this->posX >= targetX)) {
                    this->posX = targetX;
                    move->axisX = 0;
                }
            }

            if (move->axisY) {
                fx32 targetY = move->targetY;
                if ((move->startY > targetY && this->posY <= targetY) || (move->startY < targetY && this->posY >= targetY)) {
                    this->posY = targetY;
                    move->axisY = 0;
                }
            }

            if (move->axisZ) {
                fx32 targetZ = move->targetZ;
                if ((move->startZ > targetZ && this->posZ <= targetZ) || (move->startZ < targetZ && this->posZ >= targetZ)) {
                    this->posZ = targetZ;
                    move->axisZ = 0;
                }
            }

            if (move->axes != 0 && move->decel < 0) {
                s32 decel = move->decel;
                s32 v = move->speed;
                s32 stopDist = 0;

                do {
                    v += decel;
                    stopDist += v;
                } while (v > 0);

                fx32 dy = move->targetY - this->posY;
                fx32 dx = move->targetX - this->posX;
                fx32 dz = move->targetZ - this->posZ;
                move->braking = (stopDist >= FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy) + FX_Mul(dz, dz)));
            }
        } else if (move->frame >= move->frames) {
            this->posX = move->targetX;
            this->posY = move->targetY;
            if (!this->field310_4) {
                this->posZ = move->targetZ;
            }
            move->axes = 0;
        }
    }
}

// MATCHED 100%
void clFieldChr::interruptMove(FieldChrMove * move) {
    if (move->axes) {
        if ((move->stopOnChrContact & this->chrContact) || (move->stopOnMapContact & this->mapContact)) {
            move->axes = 0;
        }
    }
}

// MATCHED 100%
BOOL clFieldChr::startOrbit(u32 relative, fx32 centerX, fx32 centerY, fx32 centerZ, u32 relativeAngle, s32 angle, fx32 speed, fx32 accel, fx32 maxSpeed, fx32 decel, u32 plane, s32 dir, fx32 squash, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    if (relative == 1) {
        centerX += this->posX;
        centerY += this->posY;
        centerZ += this->posZ;
    }

    fx32 du;
    fx32 dv;
    switch (plane) {
        case 0:
            du = this->posY - centerY;
            dv = -(this->posZ - centerZ);
            break;
        case 1:
            du = this->posX - centerX;
            dv = -(this->posZ - centerZ);
            break;
        case 2:
            du = this->posX - centerX;
            dv = this->posY - centerY;
            break;
    }

    s32 startAngle = (u16)(FX_Atan2Idx(dv, du) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        endAngle = angle * dir + startAngle;
        sweep = angle;
    } else {
        endAngle = (u16)angle;

        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    if ((du == 0 && dv == 0) || sweep == 0) {
        return FALSE;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 0;
    orbit->plane = plane;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;

    orbit->centerChr = NULL;

    orbit->frame = 0;

    orbit->stopOnChrContact = stopOnChrContact;
    orbit->stopOnMapContact = stopOnMapContact;

    orbit->dir = dir;

    orbit->useVelocity = useVelocity;

    orbit->centerX = centerX;
    orbit->centerY = centerY;
    orbit->centerZ = centerZ;

    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;

    orbit->remaining = sweep;
    orbit->squash = squash;

    fx32 dist = vecLength2D(du, dv);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    orbit->radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusY = FX_Mul(orbit->radiusX, squash);
    orbit->circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);

    if (speed != 0) {
        orbit->speed = speed;
        orbit->accel = accel;
        orbit->maxSpeed = maxSpeed;
        orbit->decel = decel;
    } else {
        orbit->speed = this->moveSpeed;
        orbit->accel = this->moveAccel;
        orbit->maxSpeed = this->moveMaxSpeed;
        orbit->decel = this->moveDecel;
    }

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChr::startOrbitChr(clFieldChr * center, fx32 ofsX, fx32 ofsY, fx32 ofsZ, u32 relativeAngle, s32 angle, s32 speed, u32 plane, s32 dir, fx32 squash, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    fx32 du;
    fx32 dv;
    switch (plane) {
        case 0:
            du = this->posY - (center->posY + ofsY);
            dv = -(this->posZ - (center->posZ + ofsZ));
            break;
        case 1:
            du = this->posX - (center->posX + ofsX);
            dv = -(this->posZ - (center->posZ + ofsZ));
            break;
        case 2:
            du = this->posX - (center->posX + ofsX);
            dv = this->posY - (center->posY + ofsY);
            break;
    }

    s32 startAngle = (u16)(FX_Atan2Idx(dv, du) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        endAngle = angle * dir + startAngle;
        sweep = angle;
    } else {
        endAngle = (u16)angle;

        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    if ((du == 0 && dv == 0) || sweep == 0) {
        return FALSE;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 0;
    orbit->plane = plane;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;

    orbit->centerChr = center;

    orbit->frame = 0;

    orbit->stopOnChrContact = stopOnChrContact;
    orbit->stopOnMapContact = stopOnMapContact;

    orbit->dir = dir;

    orbit->useVelocity = useVelocity;

    orbit->centerX = ofsX;
    orbit->centerY = ofsY;
    orbit->centerZ = ofsZ;

    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;

    orbit->remaining = sweep;
    orbit->squash = squash;

    orbit->speed = orbit->maxSpeed = speed;
    orbit->accel = orbit->decel = 0;

    fx32 dist = vecLength2D(du, dv);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    orbit->radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusY = FX_Mul(orbit->radiusX, squash);
    orbit->circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChr::startOrbitTimed(u32 relative, fx32 centerX, fx32 centerY, fx32 centerZ, u32 relativeAngle, s32 angle, s32 frames, u32 plane, s32 dir, fx32 squash, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    if (relative == 1) {
        centerX += this->posX;
        centerY += this->posY;
        centerZ += this->posZ;
    }

    fx32 du;
    fx32 dv;
    switch (plane) {
        case 0:
            du = this->posY - centerY;
            dv = -(this->posZ - centerZ);
            break;
        case 1:
            du = this->posX - centerX;
            dv = -(this->posZ - centerZ);
            break;
        case 2:
            du = this->posX - centerX;
            dv = this->posY - centerY;
            break;
    }

    s32 startAngle = (u16)(FX_Atan2Idx(dv, du) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        endAngle = angle * dir + startAngle;
        sweep = angle;
    } else {
        endAngle = (u16)angle;

        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 1;
    orbit->plane = plane;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;

    orbit->centerChr = NULL;

    orbit->frame = 0;

    orbit->stopOnChrContact = stopOnChrContact;
    orbit->stopOnMapContact = stopOnMapContact;

    orbit->dir = dir;

    orbit->useVelocity = useVelocity;

    orbit->centerX = centerX;
    orbit->centerY = centerY;
    orbit->centerZ = centerZ;

    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;

    orbit->remaining = sweep;

    orbit->frames = frames;

    orbit->squash = squash;

    fx32 dist = vecLength2D(du, dv);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    orbit->radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusY = FX_Mul(orbit->radiusX, squash);

    orbit->circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);
    orbit->speed = FX_Mul(orbit->circumference, sweep) / (frames * 16);

    return TRUE;
}

// MATCHED 100%
BOOL clFieldChr::startOrbitChrTimed(clFieldChr * center, fx32 ofsX, fx32 ofsY, fx32 ofsZ, u32 relativeAngle, s32 angle, s32 frames, u32 plane, s32 dir, fx32 squash, u32 stopOnChrContact, u32 stopOnMapContact, u32 stopAtTarget, u32 useVelocity, FieldChrOrbit * orbit) {
    fx32 du;
    fx32 dv;
    switch (plane) {
        case 0:
            du = this->posY - (center->posY + ofsY);
            dv = -(this->posZ - (center->posZ + ofsZ));
            break;
        case 1:
            du = this->posX - (center->posX + ofsX);
            dv = -(this->posZ - (center->posZ + ofsZ));
            break;
        case 2:
            du = this->posX - (center->posX + ofsX);
            dv = this->posY - (center->posY + ofsY);
            break;
    }

    s32 startAngle = (u16)(FX_Atan2Idx(dv, du) + 0x4000);

    s32 endAngle;
    s32 sweep;
    if (relativeAngle == 1) {
        endAngle = angle * dir + startAngle;
        sweep = angle;
    } else {
        endAngle = (u16)angle;

        if (dir > 0) {
            sweep = endAngle - startAngle;
        } else {
            sweep = startAngle - endAngle;
        }
        if (sweep < 0) {
            sweep += 0x10000;
        }
        sweep += angle & 0xFFFF0000;
    }

    orbit->active = 1;
    orbit->paused = 0;
    orbit->timed = 1;
    orbit->plane = plane;
    orbit->stopAtTarget = stopAtTarget;
    orbit->braking = 0;

    orbit->centerChr = center;

    orbit->frame = 0;

    orbit->stopOnChrContact = stopOnChrContact;
    orbit->stopOnMapContact = stopOnMapContact;

    orbit->dir = dir;

    orbit->useVelocity = useVelocity;

    orbit->centerX = ofsX;
    orbit->centerY = ofsY;
    orbit->centerZ = ofsZ;

    orbit->startAngle = orbit->angle = startAngle;
    orbit->endAngle = endAngle;

    orbit->remaining = sweep;

    orbit->frames = frames;

    orbit->squash = squash;

    fx32 dist = vecLength2D(du, dv);
    fx32 sin = FX_SinIdx((u16)((u16)startAngle - 0x4000));
    if (sin < 0) {
        sin = -sin;
    }

    orbit->radiusX = dist + FX_Mul(dist, FX_Mul(FX_Inv(squash) - FX32_ONE, sin));
    orbit->radiusY = FX_Mul(orbit->radiusX, squash);

    orbit->circumference = ellipseCircumference(orbit->radiusX, orbit->radiusY);
    orbit->speed = FX_Mul(orbit->circumference, sweep) / (frames * 16);

    return TRUE;
}

// MATCHED 100%
void clFieldChr::endOrbit(BOOL snap, FieldChrOrbit * orbit) {
    if (orbit->active) {
        orbit->active = 0;

        if (snap) {
            orbit->angle = orbit->endAngle;

            fx32 z;
            this->calcOrbitPos(&this->posX, &this->posY, &z, orbit);

            if (!this->field310_4) {
                this->posZ = z;
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::stepOrbit(FieldChrOrbit * orbit) {
    if (orbit->active && !orbit->paused) {
        if (!orbit->timed && orbit->braking) {
            orbit->speed += orbit->decel;

            if (orbit->speed < -orbit->decel) {
                orbit->speed = -orbit->decel;
            }
        }

        fx32 angleStep = FX_Div(0x10000, FX_Div(orbit->circumference, orbit->speed));
        orbit->angle += angleStep * orbit->dir;
        orbit->remaining -= angleStep;

        fx32 x, y, z;
        this->calcOrbitPos(&x, &y, &z, orbit);

        if (orbit->useVelocity) {
            this->addVelocity(x - this->posX, y - this->posY, (this->field310_4) ? 0 : z - this->posZ);
        } else {
            this->posX = x;
            this->posY = y;

            if (!this->field310_4) {
                this->altitude += z - this->posZ;
                this->posZ = z;
            }
        }

        if (!orbit->timed && !orbit->braking && orbit->accel > 0 && orbit->speed < orbit->maxSpeed) {
            orbit->speed += orbit->accel;
            if (orbit->speed > orbit->maxSpeed) {
                orbit->speed = orbit->maxSpeed;
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::checkOrbitEnd(FieldChrOrbit * orbit) {
    if (orbit->active && !orbit->paused) {
        if (orbit->stopAtTarget) {
            if (!orbit->timed) {
                if (orbit->remaining <= 0) {
                    orbit->angle = orbit->endAngle;

                    fx32 z;
                    this->calcOrbitPos(&this->posX, &this->posY, &z, orbit);
                    if (!this->field310_4) {
                        this->posZ = z;
                    }

                    orbit->active = 0;
                } else if (orbit->decel < 0) {
                    s32 v = orbit->speed;
                    s32 stopDist = 0;
                    do {
                        v += orbit->decel;
                        stopDist += v;
                    } while (v > 0);

                    orbit->braking = (FX_Div(0x10000, FX_Div(orbit->circumference, stopDist)) >= orbit->remaining);
                }
            } else if (orbit->frame == orbit->frames) {
                orbit->angle = orbit->endAngle;

                fx32 z;
                this->calcOrbitPos(&this->posX, &this->posY, &z, orbit);
                if (!this->field310_4) {
                    this->posZ = z;
                }

                orbit->active = 0;
            }
        }

        orbit->frame++;
    }
}

// MATCHED 100%
void clFieldChr::interruptOrbit(FieldChrOrbit * orbit) {
    if (!orbit->active) {
        if ((orbit->stopOnChrContact & this->chrContact) || (orbit->stopOnMapContact & this->mapContact)) {
            orbit->active = 0;
        }
    }
}

// MATCHED 100%
void clFieldChr::calcOrbitPos(fx32 * outX, fx32 * outY, fx32 * outZ, FieldChrOrbit * orbit) {
    fx32 u = FX_Mul(orbit->radiusX, FX_CosIdx((u16)(orbit->angle - 0x4000)));
    fx32 v = FX_Mul(FX_Mul(orbit->radiusX, FX_SinIdx((u16)(orbit->angle - 0x4000))), orbit->squash);

    if (orbit->centerChr != NULL) {
        clFieldChr * center = (clFieldChr *)orbit->centerChr;
        switch (orbit->plane) {
            case ORBIT_PLANE_0:
                *outX = this->posX + (center->posX - center->prevX);
                *outY = u + (center->posY + orbit->centerY);
                *outZ = center->posZ + orbit->centerZ - v;
                break;
            case ORBIT_PLANE_1:
                *outX = u + (center->posX + orbit->centerX);
                *outY = this->posY + (center->posY - center->prevY);
                *outZ = center->posZ + orbit->centerZ - v;
                break;
            case ORBIT_PLANE_2:
                *outX = u + (center->posX + orbit->centerX);
                *outY = v + (center->posY + orbit->centerY);
                *outZ = this->posZ + (center->posZ - center->prevZ);
                break;
        }
    } else {
        switch (orbit->plane) {
            case ORBIT_PLANE_0:
                *outX = this->posX;
                *outY = orbit->centerY + u;
                *outZ = orbit->centerZ - v;
                break;
            case ORBIT_PLANE_1:
                *outX = orbit->centerX + u;
                *outY = this->posY;
                *outZ = orbit->centerZ - v;
                break;
            case ORBIT_PLANE_2:
                *outX = orbit->centerX + u;
                *outY = orbit->centerY + v;
                *outZ = this->posZ;
                break;
        }
    }
}

// MATCHED 100%
void clFieldChr::moveByPad(BOOL useButtons) {
    fx32 dx, dy;
    if (this->readPadDir(useButtons, &dx, &dy)) {
        this->startMoveTimed(1, dx, dy, 0, 1, 0, 0, 1, 1, &this->move);
    }
}

// MATCHED 100%
void clFieldChr::updateShadowHeight() {
    this->shadowDist = this->altitude;

    if (this->chrBelow != NULL) {
        s32 dist = this->posZ - (this->chrBelow->posZ + this->chrBelow->chrBoxHeight);
        if (this->shadowDist >= dist) {
            this->shadowDist = dist;
        } else {
            this->chrBelow = NULL;
        }
    }
}

// MATCHED 100%
void clFieldChr::startJump(fx32 vel, fx32 gravity, fx32 terminalVel) {
    if (gravity == -1) {
        gravity = this->defaultJumpGravity;
    }
    this->jumpGravity = gravity;

    if (vel == -1) {
        vel = this->defaultJumpVel;
    } else if (vel == 0) {
        vel = -this->jumpGravity;
    }
    this->jumpVel = vel;

    if (terminalVel == -1) {
        terminalVel = this->defaultJumpTerminalVel;
    }
    this->jumpTerminalVel = terminalVel;

    this->airborne = 1;
    this->jumpPaused = 0;

    this->fallFrames = 0;

    this->jumpStartZ = this->posZ;
}

// MATCHED 100%
void clFieldChr::startJumpToHeight(fx32 height, fx32 gravity, fx32 terminalVel) {
    fx32 vel = 0;
    if (height != 0) {
        if (gravity == -1) {
            gravity = this->defaultJumpGravity;
        }

        fx32 reached = 0;
        do {
            vel += gravity;
            reached += vel;
        } while (reached < height);

        reached -= height;
        if (reached > 0) {
            vel -= FX_Mul(FX_Div(reached, vel), gravity);
        }
    }

    this->startJump(vel, gravity, terminalVel);
}

// MATCHED 100%
void clFieldChr::updateJump() {
    if (this->airborne && !this->jumpPaused) {
        this->altitude += this->jumpVel;
        this->posZ += this->jumpVel;

        if (this->jumpVel <= 0 && this->altitude <= 0) {
            this->posZ -= this->altitude;
            this->altitude = 0;

            this->endJump();
        } else {
            if (this->jumpVel < 0) {
                this->fallFrames++;
            }

            this->jumpVel -= this->jumpGravity;
            if (this->jumpTerminalVel < 0 && this->jumpVel < this->jumpTerminalVel) {
                this->jumpVel = this->jumpTerminalVel;
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::endJump() {
    this->airborne = 0;
    this->fell = 0;

    this->jumpStartZ = -1;
}

// MATCHED 100%
void clFieldChr::startHopShake() {
    this->pause();

    this->startJump(FX32_CONST(3.9397f), FX32_CONST(0.125f), -1);

    this->hopShakeState = 1;

    this->field2b0_24 = 0;
}

// MATCHED 100%
void clFieldChr::endHopShake() {
    if (this->hopShakeState != 0) {
        if (this->hopShakeState == 1) {
            this->endJump();

            this->field2b0_24 = 63;
        }

        this->resume();

        this->hopShakeState = 0;
        this->drawOfsX = 0;
    }
}

// MATCHED 100%
void clFieldChr::updateHopShake() {
    switch (this->hopShakeState) {
        case 0:
            break;
        case 1: {
            if (this->jumpVel <= 0) {
                this->field2b0_24 = 63;
            }

            if (!this->airborne) {
                if (this->jumpStartZ >= this->posZ || this->altitude == 0) {
                    this->hopShakeTimer = 3;
                    this->hopShakeState = 2;
                } else {
                    this->startJump(0, FX32_CONST(0.125f), -1);
                }
            }
            break;
        }
        case 2: {
            if (--this->hopShakeTimer == 0) {
                this->hopShakeTimer = 60;
                this->hopShakeState = 3;
            }
            break;
        }
        case 3: {
            if (--this->hopShakeTimer == 0) {
                this->endHopShake();
            } else {
                this->drawOfsX = hopShakeOfsX[this->hopShakeTimer & 3];
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::showCellAnime() {
    clFieldCellAnime * anime = this->cellAnime;
    if (!anime->visible) {
        anime->loadedCell = -1;
    }
    anime->visible = 1;

    if (this->visible && this->hasShadow && this->shadowDist > 0) {
        clFieldCellAnime * anime = this->shadowAnime;
        if (!anime->visible) {
            anime->loadedCell = -1;
        }
        anime->visible = 1;
    }
}

// MATCHED 100%
void clFieldChr::hideCellAnime() {
    this->cellAnime->visible = 0;

    if (this->shadowAnime != NULL) {
        this->shadowAnime->visible = 0;
    }
}

// MATCHED 100%
void clFieldChr::updateMapRange() {
    FieldMapPoly * poly = ((clField *)this->field)->mapPolys;

    if (poly != NULL) {
        fx32 minX = (this->posX < this->prevX) ? this->posX : this->prevX;
        fx32 startX = this->mapBoxLeft + minX - FX32_CONST(128) - this->moveSpeed;
        while (!poly->last && poly->vtx[0].x < startX) {
            poly++;
        }
    }

    this->firstPoly = poly;

    fx32 maxX = (this->posX >= this->prevX) ? this->posX : this->prevX;
    this->polyEndX = this->mapBoxRight + maxX + FX32_CONST(16);

    if (this->posX <= this->prevX) {
        this->sweepLeft = this->posX;
        this->sweepRight = this->prevX;
    } else {
        this->sweepLeft = this->prevX;
        this->sweepRight = this->posX;
    }

    this->sweepLeft += this->mapBoxLeft - this->moveSpeed;
    this->sweepRight += this->mapBoxRight + this->moveSpeed;

    if (this->posY <= this->prevY) {
        this->sweepTop = this->posY;
        this->sweepBottom = this->prevY;
    } else {
        this->sweepTop = this->prevY;
        this->sweepBottom = this->posY;
    }

    this->sweepTop += this->mapBoxTop - this->moveSpeed;
    this->sweepBottom += this->mapBoxBottom + this->moveSpeed;
}

// MATCHED 100%
void clFieldChr::restoreCellAnime() {
    this->clFieldChrPrim::restoreCellAnime();

    if (this->shadowAnime != NULL && this->cellAnime->state != 0) {
        UnkStruct_FF8 * shadowCharRes = data_ov004_0210fda8->field6c4;
        UnkStruct_FFC * shadowPlttRes = data_ov004_0210fda8->field1030;
        this->shadowAnime->initAlloc(this->field->unk_virtual_05(), 0, this->field->unk_virtual_06(), this->field->unk_virtual_07(), shadowCharRes->field04Res, shadowCharRes->field08, shadowPlttRes->field04Raw, NULL);

        clFieldCellAnime * anime;
        u32 visible = this->hasShadow;
        anime = this->shadowAnime;
        if (!anime->visible && visible == 1) {
            anime->loadedCell = -1;
        }
        anime->visible = visible;
    }
}

// MATCHED 100%
void clFieldChr::cancelActions() {
    this->clFieldChrPrim::cancelActions();

    this->autoMoveOn = 0;
    this->autoMoveMoving = 0;

    this->endJump();
}

// MATCHED 100%
void clFieldChr::pause() {
    this->clFieldChrPrim::pause();

    this->jumpPaused = 1;
    this->autoMovePaused = 1;
}

// MATCHED 100%
void clFieldChr::resume() {
    this->clFieldChrPrim::resume();

    this->jumpPaused = 0;
    this->autoMovePaused = 0;
}

// MATCHED 100%
void clFieldChr::setWanderArea(s32 left, s32 top, s32 right, s32 bottom) {
    this->wanderLeft = left;
    this->wanderTop = top;
    this->wanderRight = right;
    this->wanderBottom = bottom;

    this->wanderAreaSet = 1;
}

// MATCHED 100%
s32 clFieldChr::addWanderPattern(FieldChrWanderParam * param, s32 slot) {
    // TODO: See if there's a way to write this without `goto` instruction
    if (slot == -1) {
        for (slot = 0; slot < 4; slot++) {
            if (!this->wanderPatterns[slot].used) {
                goto found;
            }
        }
    } else if (!this->wanderPatterns[slot].used) {
        goto found;
    }

    return -1;

found:

    this->wanderPatterns[slot].dirSet = param->dirSet;
    this->wanderPatterns[slot].wait = param->wait;

    this->wanderPatterns[slot].animeSpeed = param->animeSpeed;
    this->wanderPatterns[slot].speed = param->speed;
    this->wanderPatterns[slot].distance = param->distance << FX32_SHIFT;
    this->wanderPatterns[slot].used = 1;

    this->wanderCount++;

    return slot;
}

// MATCHED 100%
void clFieldChr::removeWanderPattern(s32 slot) {
    if (slot == -1) {
        for (slot = 0; slot < 4; slot++) {
            if (this->wanderPatterns[slot].used) {
                this->wanderPatterns[slot].used = 0;
                this->wanderCount--;
            }
        }
    } else if (this->wanderPatterns[slot].used) {
        this->wanderPatterns[slot].used = 0;
        this->wanderCount--;
    }

    if (this->wanderCount == 0) {
        this->stopAutoMove();
    }
}

// MATCHED 100%
void clFieldChr::startWanderStep() {
    fx32 x, y;
    for (s32 tries = 8; tries != 0; tries--) {

        this->wanderIndex = rand_range(this->wanderCount);

        FieldChrWanderPattern * pattern = &this->wanderPatterns[this->wanderIndex];

        u32 dir;
        switch (pattern->dirSet) {
            case 0: {
                dir = rand() & 7;
                break;
            }
            case 2: {
                dir = (rand() & 1) * 4 + 2;
                break;
            }
            case 4: {
                dir = (rand() & 3) * 2;
                break;
            }
        }

        dir8ToVec(dir, pattern->distance, &x, &y);
        x += this->posX;
        y += this->posY;

        if (dir == 0 || dir == 1 || dir == 7) {
            fx32 limit = this->wanderTop << FX32_SHIFT;
            if (y + this->mapBoxTop < limit) {
                if (!this->wanderClamp) {
                    continue;
                }

                limit -= this->mapBoxTop;
                if (dir & 1) {
                    fx32 over = limit - y;
                    if (dir == 1) {
                        over = -over;
                    }
                    x += over;
                }

                y = limit;
            }
        } else if (dir - 3 <= 2) {
            fx32 limit = this->wanderBottom << FX32_SHIFT;
            if (y + this->mapBoxBottom > limit) {
                if (!this->wanderClamp) {
                    continue;
                }

                limit -= this->mapBoxBottom;
                if (dir & 1) {
                    fx32 over = y - limit;
                    if (dir == 3) {
                        over = -over;
                    }
                    x += over;
                }

                y = limit;
            }
        }

        if (dir - 5 <= 2) {
            fx32 limit = this->wanderLeft << FX32_SHIFT;
            if (x + this->mapBoxLeft < limit) {
                if (!this->wanderClamp) {
                    continue;
                }

                limit -= this->mapBoxLeft;
                if (dir & 1) {
                    fx32 over = limit - x;
                    if (dir == 5) {
                        over = -over;
                    }

                    y += over;
                }

                x = limit;
            }
        } else if (dir - 1 <= 2) {
            fx32 limit = this->wanderRight << FX32_SHIFT;
            if (x + this->mapBoxRight > limit) {
                if (!this->wanderClamp) {
                    continue;
                }

                limit -= this->mapBoxRight;
                if (dir & 1) {
                    fx32 over = x - limit;
                    if (dir == 3) {
                        over = -over;
                    }

                    y += over;
                }

                x = limit;
            }
        }

        if (x != this->posX || y != this->posY) {
            this->startMove(0, x, y, this->posZ, pattern->speed, 0, pattern->speed, -pattern->speed, 63, 63, 1, 1, &this->move);
            this->setAnimeSpeed(pattern->animeSpeed);

            this->autoMoveOn = 1;
            this->autoMoveMoving = 1;
            this->autoMovePaused = 0;
            this->autoMovePatrol = 0;
            break;
        }
    }
}

// MATCHED 100%
void clFieldChr::setPatrolPath(s16 * data, s32 count) {
    this->patrolPingPong = data[0];
    this->patrolRandom = data[2];

    fx32 * dst = this->patrolPoints;
    this->patrolWait = data[3];

    this->patrolCount = count;
    this->patrolSet = 1;

    s16 relative = data[1];
    data += 4;
    if (relative == 0) {
        while (count != 0) {
            dst[0] = data[0] << FX32_SHIFT;
            dst[1] = data[1] << FX32_SHIFT;

            data += 2;
            dst += 2;
            count--;
        }
    } else {
        fx32 x = this->posX;
        fx32 y = this->posY;
        dst[0] = x;
        dst[1] = y;
        dst += 2;

        while (count != 0) {
            x += data[0] << FX32_SHIFT;
            dst[0] = x;

            y += data[1] << FX32_SHIFT;
            dst[1] = y;

            data += 2;
            dst += 2;
            count--;
        }

        this->patrolCount++;
    }
}

// MATCHED 100%
void clFieldChr::clearPatrolPath() {
    this->patrolSet = 0;

    this->stopAutoMove();
}

// MATCHED 100%
void clFieldChr::startPatrol() {
    if (this->patrolSet) {
        fx32 * point = this->patrolPoints;
        s32 remaining = this->patrolCount;
        while (remaining != 0) {
            if (point[0] != this->posX || point[1] != this->posY) {
                this->startMove(0, point[0], point[1], this->posZ, 0, 0, 0, 0, 0, 0, 1, 1, &this->move);

                this->autoMoveOn = 1;
                this->autoMoveMoving = 1;
                this->autoMovePaused = 0;
                this->autoMovePatrol = 1;

                break;
            }

            remaining--;
            point += 2;
        }

        this->patrolIndex = 0;
        this->patrolReverse = 0;
    }
}

// MATCHED 100%
void clFieldChr::nextPatrolPoint() {
    s32 index;
    if (!(this->patrolRandom ? (rand() & 1) : this->patrolReverse)) {
        index = this->patrolIndex + 1;
        if (index >= this->patrolCount) {
            if (this->patrolPingPong) {
                index = this->patrolCount - 2;
                this->patrolReverse = 1;
            } else {
                index = 0;
            }
        }
    } else {
        index = this->patrolIndex - 1;
        if (index < 0) {
            if (!this->patrolPingPong) {
                index = this->patrolCount - 1;
            } else {
                this->patrolReverse = 0;
                index = 1;
            }
        }
    }

    fx32 * points = this->patrolPoints;
    s32 offset = index * 2;
    this->startMove(0, points[offset], points[offset + 1], this->posZ, 0, 0, 0, 0, 0, 0, 1, 1, &this->move);

    this->patrolIndex = index;
    this->autoMoveMoving = 1;
}

// MATCHED 100%
void clFieldChr::stopAutoMove() {
    if (this->autoMoveOn) {
        this->autoMoveOn = 0;
        if (this->autoMoveMoving) {
            this->endMove(FALSE, &this->move);
            this->autoMoveMoving = 0;
        }
    }
}

// MATCHED 100%
void clFieldChr::pauseAutoMove() {
    if (this->autoMoveOn) {
        this->autoMovePaused = 1;
        if (this->autoMoveMoving && this->move.axes != 0) {
            this->move.paused = 1;
        }
    }
}

// MATCHED 100%
void clFieldChr::resumeAutoMove() {
    if (this->autoMoveOn) {
        this->autoMovePaused = 0;
        if (this->autoMoveMoving && this->move.axes != 0) {
            this->move.paused = 0;
        }
    }
}

// MATCHED 100%
void clFieldChr::updateAutoMove() {
    if (this->autoMoveOn && !this->autoMovePaused) {
        BOOL screen = this->screen;
        BOOL flag = FALSE;
        UnkStruct_F6C * info = data_ov004_0210fda8->field6c;

        if (!info->field10_1 && info->field10_0) {
            flag = TRUE;
        }

        if (screen != (flag != FALSE) || this != info->field00[info->field10_1]->func_ov004_020876f8()->field3bc) {
            if (this->autoMoveMoving) {
                if (this->move.axes == 0) {
                    if (!this->autoMovePatrol) {
                        if ((s32)this->wanderPatterns[this->wanderIndex].wait > 0) {
                            this->autoMoveWait = this->wanderPatterns[this->wanderIndex].wait;
                            this->autoMoveMoving = 0;
                        } else {
                            this->startWanderStep();
                        }
                    } else if (this->wanderLeft > 0) {
                        this->autoMoveWait = this->wanderLeft;
                        this->autoMoveMoving = 0;
                    } else {
                        this->nextPatrolPoint();
                    }
                }
            } else {
                if (this->autoMoveWait != 0) {
                    this->autoMoveWait--;
                }

                if (this->autoMoveWait == 0) {
                    if (!this->autoMovePatrol) {
                        this->startWanderStep();
                    } else {
                        this->nextPatrolPoint();
                    }
                }
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::func_ov004_020a40c8(clFieldChr * param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, fx32 param7) {
    if (!param1->field246_4) {
        if (this->field3a8 == NULL || this->field3a8->posZ + this->field3a8->chrBoxHeight < param7) {
            this->field3a8 = param1;
        }

        if (param1->field310_31 && param1->altitude >= 0) {
            if (this->chrBelow == NULL || this->chrBelow->posZ + this->chrBelow->chrBoxHeight < param7) {
                if (this->shadowSize == 1 || this->shadowSize == 2 || param1->getChrType() == 4) {
                    if (!param1->field246_4) {
                        if (this->posX <= param1->posX + param1->chrBoxRight && this->posX >= param1->posX + param1->chrBoxLeft
                            && this->posY <= param1->posY + param1->chrBoxBottom && this->posY >= param1->posY + param1->chrBoxTop) {
                            this->chrBelow = param1;
                        }
                    }
                }
            }
        }
    }
}

// MATCHED 100%
u32 clFieldChr::func_ov004_020a41e4(clFieldChr * param1, u32 param2, u32 param3) { return 0; }

// MATCHED 100%
BOOL clFieldChr::isOnPolyWithAttrs(u32 attrMask, BOOL param2) {
    FieldMapPoly * poly = this->firstPoly;
    fx32 corners[2][4];

    if (poly == NULL) {
        return FALSE;
    }

    corners[0][0] = corners[0][1] = this->posX + this->mapBoxLeft;
    corners[0][3] = corners[0][2] = this->posX + this->mapBoxRight;
    corners[1][0] = corners[1][3] = this->posY + this->mapBoxTop;
    corners[1][1] = corners[1][2] = this->posY + this->mapBoxBottom;

    while (poly->vtx[0].x < this->polyEndX) {
        if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && poly->minY <= this->sweepBottom && poly->maxY >= this->sweepTop) {
            u32 hits = 0;
            u32 i;

            for (i = 0; i < 4; i++) {
                s32 cls;
                fx32 y = corners[1][i];
                fx32 x = corners[0][i];
                cls = classifyPointInPoly(poly, x, y, 15);

                if (cls != -1) {
                    fx32 height = getPolyHeightAt(poly, x, y, param2);

                    if (height == this->posZ || ((attrMask & 1) && height >= this->posZ)) {
                        if (cls == 2) {
                            hits = 4;
                        } else {
                            hits++;
                        }
                    }
                }
            }

            if (hits > 2 && (attrMask & poly->attrs)) {
                return TRUE;
            }
        }

        if (poly->last) {
            break;
        }

        poly++;
    }

    return FALSE;
}

// MATCHED 100%
u32 clFieldChr::getBlockedCorners(fx32 corners[2][4]) {
    FieldMapPoly * poly = this->firstPoly;

    if (poly == NULL) {
        return 15;
    }

    u32 blocked = 0;
    u32 onPoly = 0;

    while (poly->vtx[0].x < this->polyEndX) {
        if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && poly->minY <= this->sweepBottom && poly->maxY >= this->sweepTop) {
            u32 highMask = this->getHighVtxMask(poly, this->posZ, this->posZ + this->mapBoxHeight);
            u32 mask = 0;
            u32 hits = 0;
            u32 i;
            u32 bit = 1;

            i = 0;
            while (i < 4) {
                s32 cls = classifyPointInPoly(poly, corners[0][i], corners[1][i], 15);

                if (cls != -1) {
                    onPoly |= bit;

                    if (highMask) {
                        if (getPolyHeightAt(poly, corners[0][i], corners[1][i], TRUE) > this->posZ) {
                            if (cls == 2) {
                                hits = 4;
                            } else if ((cls & 15) == 1 && (!((1 << (3 - MATH_CLZ(cls))) & poly->wallEdges) || (1 << (3 - MATH_CLZ(cls))) & poly->field00_14)) {
                                hits = 4;
                            } else {
                                hits++;
                            }

                            mask |= bit;
                        }
                    }
                }

                i++;
                bit <<= 1;
            }

            if (hits > 2) {
                blocked |= mask;
            }
        }

        if (poly->last) {
            break;
        }

        poly++;
    }

    return (onPoly ^ 15) | blocked;
}

// MATCHED 100%
void clFieldChr::func_ov004_020a4578(clFieldChr * param1, u32 * param2, u32 * param3, u32 * param4, u32 * param5) {
    *param2 = param1->func_ov004_020a4628(this) & param1->field2a8_4;
    *param3 = param1->func_ov004_020a4638(this) & param1->field2a8_7;
    *param4 = param1->func_ov004_020a4648(this) & param1->field2a8_3;
    *param5 = param1->func_ov004_020a4658(this) & param1->field2a8_6;
}

// MATCHED 100%
u32 clFieldChr::func_ov004_020a4628(clFieldChr * param1) {
    return param1->field2a8_3;
}

// MATCHED 100%
u32 clFieldChr::func_ov004_020a4638(clFieldChr * param1) {
    return param1->field2a8_6;
}

// MATCHED 100%
u32 clFieldChr::func_ov004_020a4648(clFieldChr * param1) {
    return param1->field2a8_4;
}

// MATCHED 100%
u32 clFieldChr::func_ov004_020a4658(clFieldChr * param1) {
    return param1->field2a8_7;
}

// MATCHED 100%
u32 clFieldChr::getPolyAdjacency(FieldMapPoly * polyA, FieldMapPoly * polyB) {
    if (polyA == polyB) {
        return 4;
    }

    FieldMapVtx * aCur;
    FieldMapVtx * aPrev;
    s32 aLeft = polyA->vtxCount;
    aCur = polyA->vtx;
    aPrev = aCur + aLeft - 1;

    u32 result = 0;

    while (aLeft != 0) {
        s32 bCount = polyB->vtxCount;
        FieldMapVtx * bCur = polyB->vtx;
        FieldMapVtx * bPrev = bCur + bCount - 1;

        s32 bLeft = bCount;
        while (bLeft != 0) {
            if (aPrev->x == bCur->x && aPrev->y == bCur->y) {
                if (aCur->x == bPrev->x && aCur->y == bPrev->y) {
                    if (aPrev->z != bCur->z || aCur->z != bPrev->z) {
                        return 1;
                    } else {
                        return 2;
                    }
                }

                if (aPrev->z == bCur->z) {
                    result = 3;
                }
            }

            bPrev = bCur;
            bCur++;
            bLeft--;
        }

        aPrev = aCur;
        aCur++;
        aLeft--;
    }

    return result;
}

// MATCHED 100%
void clFieldChr::resolveGround(fx32 corners[2][4], fx32 prevCorners[2][4], u32 force) {
    u32 cornerMask;
    u32 hits;
    u32 i;
    u32 bit;

    fx32 oldGroundX = this->groundX;
    FieldMapPoly * poly = this->firstPoly;
    fx32 oldGroundY = this->groundY;

    if (poly == NULL) {
        return;
    }

    if (force != 0 || (this->altitude > 0 && this->posZ > this->prevZ)) {
        fx32 ceilingZ = 0x7FFFFFFF;

        while (poly->vtx[0].x < this->polyEndX) {
            if (poly->field00_1 == 1 && (poly->mask & this->polyMask) && poly->vtx[0].bottom < ceilingZ &&
                poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && poly->minY <= this->sweepBottom && poly->maxY >= this->sweepTop) {
                cornerMask = 0;
                u32 vtxInside = 0;
                hits = 0;
                i = 0;
                bit = 1;

                while (i < 4) {
                    s32 cls = classifyPointInPoly(poly, corners[0][i], corners[1][i], 15);

                    if (cls != -1) {
                        cornerMask |= bit;

                        if (cls == 2) {
                            hits = 4;
                        } else {
                            hits++;
                        }
                    }

                    i++;
                    bit <<= 1;
                }

                if (cornerMask != 0 && hits >= 3 && poly->vtx[0].bottom >= this->prevZ) {
                    ceilingZ = poly->vtx[0].bottom;
                    cornerMask = 15;
                } else if (hits <= 2) {
                    u32 j = 0;
                    u32 vbit = 1;

                    while (j < poly->vtxCount) {
                        if (poly->vtx[j].x > corners[0][0] && poly->vtx[j].x < corners[0][2] && poly->vtx[j].y > corners[1][0] && poly->vtx[j].y < corners[1][2]) {
                            vtxInside |= vbit;
                        }

                        j++;
                        vbit <<= 1;
                    }

                    if (vtxInside != 0 && poly->vtx[0].bottom > this->posZ) {
                        ceilingZ = poly->vtx[0].bottom;
                    }
                }

                if (cornerMask != 15 && vtxInside == 0 && poly->vtx[0].bottom > this->posZ &&
                    this->boxCrossesPolyEdges(corners, poly, this->posZ, 2)) {
                    ceilingZ = poly->vtx[0].bottom;
                }
            }

            if (poly->last) {
                break;
            }

            poly++;
        }

        if (ceilingZ != 0x7FFFFFFF) {
            fx32 over = this->posZ + this->mapBoxHeight - ceilingZ;
            if (over > 0) {
                if (this->resolveOn) {
                    this->posZ -= over;
                    this->altitude -= over;

                    if (this->airborne && this->jumpVel > 0) {
                        this->jumpVel = -this->jumpVel;
                    }
                }

                this->mapContact |= MAP_CONTACT_CEILING;
            }
        }
    }

    FieldMapPoly * groundPoly = NULL;
    fx32 groundX;
    fx32 groundY;
    fx32 groundZ = -1;
    this->findGroundPoly(corners, &groundX, &groundY, &groundZ, &groundPoly);

    if (prevCorners != NULL && groundPoly != NULL) {
        FieldMapPoly * prevPoly = NULL;
        fx32 prevX;
        fx32 prevY;
        fx32 prevZ = -1;
        this->findGroundPoly(prevCorners, &prevX, &prevY, &prevZ, &prevPoly);

        if (prevZ != -1 && prevZ + ((prevPoly->shape == POLY_SHAPE_0) ? 0x4000 : 0) < groundZ && this->getPolyAdjacency(groundPoly, prevPoly) <= 1) {
            groundX = prevX;
            groundY = prevY;
            groundZ = prevZ;
            groundPoly = prevPoly;
            this->needPushOut = 1;
        }
    }

    this->groundX = groundX;
    this->groundY = groundY;
    this->groundPoly = groundPoly;

    if (groundZ >= 0) {
        this->altitude = this->posZ - groundZ;
    }

    if (this->altitude <= this->defaultJumpGravity) {
        if (this->collideGroundOn && (!this->airborne || this->jumpVel < 0)) {
            if (this->resolveOn) {
                this->posZ -= this->altitude;

                if (this->posZ < 0) {
                    this->posZ = 0;
                }

                this->altitude = 0;
                this->endJump();

                if (this->prevAltitude > 0) {
                    this->mapContact |= MAP_CONTACT_LANDED;
                    this->needPushOut = 1;
                }
            } else {
                this->mapContact |= MAP_CONTACT_LANDED;
            }
        }
    } else if (this->field310_4 && !this->airborne && this->prevCarrierId < 0) {
        BOOL sloped = FALSE;
        fx32 oldHeight;
        FieldMapPoly * ground = this->prevGroundPoly;

        if (ground != NULL && ground->shape == POLY_SHAPE_0) {
            sloped = TRUE;
        }

        if (!sloped) {
            ground = this->groundPoly;
        }

        BOOL drop;
        if (ground != NULL) {
            oldHeight = getPolyHeightAt(ground, oldGroundX, oldGroundY, TRUE);

            fx32 newHeight;
            if (this->prevGroundPoly == this->groundPoly) {
                newHeight = getPolyHeightAt(ground, this->groundX, this->groundY, TRUE);
            } else {
                newHeight = getPolyHeightAt(ground, oldGroundX + this->posX - this->prevX, oldGroundY + this->posY - this->prevY, TRUE);
            }

            drop = MATH_ABS(oldHeight - newHeight) < this->altitude - 0x6000;
        } else {
            drop = FALSE;
        }

        if (drop) {
            this->startJump(0, -1, -1);
            this->fell = 1;
        } else {
            this->posZ -= this->altitude;
            this->altitude = 0;
        }
    }
}

// MATCHED 100%
void clFieldChr::findGroundPoly(fx32 corners[2][4], fx32 * outX, fx32 * outY, fx32 * outZ, FieldMapPoly ** outPoly) {
    FieldMapPoly * poly = this->firstPoly;

    while (poly->vtx[0].x < this->polyEndX) {
        if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && poly->minY <= this->sweepBottom && poly->maxY >= this->sweepTop &&
            this->getHighVtxMask(poly, *outZ, this->posZ + this->mapBoxHeight)) {
            fx32 bestX;
            fx32 bestY;
            fx32 bestZ = *outZ;
            FieldMapPoly * bestPoly = NULL;
            u32 cornerMask = 0;
            u32 cornerCount = 0;
            u32 vtxMask = 0;
            u32 vtxCount = 0;
            u32 hits = 0;
            u32 i = 0;
            u32 bit = 1;

            while (i < 4) {
                s32 cls = classifyPointInPoly(poly, corners[0][i], corners[1][i], 15);

                if (cls != -1) {
                    cornerMask |= bit;
                    cornerCount++;

                    if (cls == 2) {
                        hits = 4;
                    } else {
                        hits++;
                    }
                }

                i++;
                bit <<= 1;
            }

            if (cornerMask != 0 && this->findGroundAtCorners(corners, poly, &bestX, &bestY, &bestZ, cornerMask, cornerCount)) {
                bestPoly = poly;
            }

            if (hits <= 2) {
                u32 j = 0;
                u32 vbit = 1;

                while (j < poly->vtxCount) {
                    if (poly->vtx[j].x > corners[0][0] && poly->vtx[j].x < corners[0][2] && poly->vtx[j].y > corners[1][0] && poly->vtx[j].y < corners[1][2]) {
                        vtxMask |= vbit;
                        vtxCount++;
                    }

                    j++;
                    vbit <<= 1;
                }

                if (vtxMask != 0 && this->findGroundAtVertices(corners, poly, &bestX, &bestY, &bestZ, vtxMask, vtxCount)) {
                    bestPoly = poly;
                }
            }

            if (cornerMask != 15 && vtxMask == 0) {
                fx32 edgeX;
                fx32 edgeY;
                fx32 edgeZ;

                if (this->findEdgeCrossing(corners, 15, poly, 15, &edgeX, &edgeY, &edgeZ, -1, 2)) {
                    if (edgeZ >= bestZ) {
                        bestPoly = poly;
                        bestX = edgeX;
                        bestY = edgeY;
                        bestZ = edgeZ;
                    }
                } else if (hits <= 2) {
                    bestPoly = NULL;
                    bestZ = *outZ;
                }
            }

            if (bestPoly != NULL && bestZ > *outZ) {
                *outX = bestX;
                *outY = bestY;
                *outZ = bestZ;
                *outPoly = bestPoly;
            }
        }

        if (poly->last) {
            break;
        }

        poly++;
    }
}

// MATCHED 100%
BOOL clFieldChr::boxCrossesPolyEdges(fx32 corners[2][4], FieldMapPoly * poly, fx32 z, s32 minCount) {
    if (poly->vtx[0].z <= z && poly->vtx[1].z <= z && poly->vtx[2].z <= z) {
        return FALSE;
    }

    fx32 px = corners[0][0];

    if (poly->vtx[0].x < px) {
        if (poly->vtx[1].x < px && poly->vtx[2].x < px) {
            if (poly->vtxCount < 4 || poly->vtx[3].x < px) {
                return FALSE;
            }
        }
    } else {
        px = corners[0][3];

        if (poly->vtx[0].x > px && poly->vtx[1].x > px && poly->vtx[2].x > px) {
            if (poly->vtxCount < 4 || poly->vtx[3].x > px) {
                return FALSE;
            }
        }
    }

    fx32 py = corners[1][0];

    if (poly->vtx[0].y < py) {
        if (poly->vtx[1].y < py && poly->vtx[2].y < py) {
            if (poly->vtxCount < 4 || poly->vtx[3].y < py) {
                return FALSE;
            }
        }
    } else {
        py = corners[1][1];

        if (poly->vtx[0].y > py && poly->vtx[1].y > py && poly->vtx[2].y > py) {
            if (poly->vtxCount < 4 || poly->vtx[3].y > py) {
                return FALSE;
            }
        }
    }

    FieldMapVtx * v1 = poly->vtx;
    FieldMapVtx * v0 = v1 + poly->vtxCount - 1;

    // TODO: See if we can remove the triple increment
    for (s32 e = poly->vtxCount - 1; e >= 0; e--, v1 = v0, v0--) {
        if (z < v0->z || z < v1->z) {
            if (v0->x < corners[0][0]) {
                if (v1->x < corners[0][0]) {
                    continue;
                }
            } else if (v0->x > corners[0][3] && v1->x > corners[0][3]) {
                continue;
            }

            if (v0->y < corners[1][0]) {
                if (v1->y < corners[1][0]) {
                    continue;
                }
            } else if (v0->y > corners[1][1] && v1->y > corners[1][1]) {
                continue;
            }

            fx32 edgeDx = v1->x - v0->x;
            fx32 edgeDy = v1->y - v0->y;
            u32 count = 0;
            fx32 * b0 = &corners[0][3];
            fx32 * b1 = corners[0];
            s32 left = 4;

            while (left > 0) {
                fx32 bx0 = b0[0];
                fx32 by0 = b0[4];
                fx32 bx1 = b1[0];
                fx32 by1 = b1[4];
                fx32 boxDx = bx1 - bx0;
                fx32 boxDy = by1 - by0;
                fx32 denom = FX_Mul(boxDx, edgeDy) - FX_Mul(boxDy, edgeDx);

                if (denom != 0) {
                    px = v0->x;
                    py = v0->y;
                    fx32 relX = bx0 - px;
                    fx32 relY = by0 - py;
                    fx32 numT = FX_Mul(relY, edgeDx) - FX_Mul(relX, edgeDy);
                    fx32 numU = FX_Mul(relY, boxDx) - FX_Mul(relX, boxDy);

                    if ((denom > 0 && numT >= 0 && numT <= denom && numU >= 0 && numU <= denom) || (denom < 0 && numT <= 0 && denom <= numT && numU <= 0 && denom <= numU)) {
                        if (edgeDx != 0) {
                            px = bx0 + FX_Div(FX_Mul(boxDx, numT), denom);
                        }

                        if (edgeDy != 0) {
                            py = by0 + FX_Div(FX_Mul(boxDy, numT), denom);
                        }

                        if (minCount == 1 || ((px != bx0 || py != by0) && (px != bx1 || py != by1))) {
                            count++;
                        }
                    }
                }

                left--;
                b1 = b0;
                b0--;
            } ;

            if (count >= minCount) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

// MATCHED 100%
BOOL clFieldChr::findEdgeCrossing(fx32 corners[2][4], u32 boxEdges, FieldMapPoly * poly, u32 polyEdges, fx32 * outX, fx32 * outY, fx32 * outZ, s32 minZ, s32 minCount) {
    if (poly->vtx[0].z <= minZ && poly->vtx[1].z <= minZ && poly->vtx[2].z <= minZ) {
        return FALSE;
    }

    if (poly->vtx[0].bottom > this->posZ) {
        return FALSE;
    }

    fx32 boxX = corners[0][0];

    if (poly->vtx[0].x < boxX) {
        if (poly->vtx[1].x < boxX && poly->vtx[2].x < boxX) {
            if (poly->vtxCount < 4 || poly->vtx[3].x < boxX) {
                return FALSE;
            }
        }
    } else {
        boxX = corners[0][3];

        if (poly->vtx[0].x > boxX && poly->vtx[1].x > boxX && poly->vtx[2].x > boxX) {
            if (poly->vtxCount < 4 || poly->vtx[3].x > boxX) {
                return FALSE;
            }
        }
    }

    fx32 boxY = corners[1][0];

    if (poly->vtx[0].y < boxY) {
        if (poly->vtx[1].y < boxY && poly->vtx[2].y < boxY) {
            if (poly->vtxCount < 4 || poly->vtx[3].y < boxY) {
                return FALSE;
            }
        }
    } else {
        boxY = corners[1][1];

        if (poly->vtx[0].y > boxY && poly->vtx[1].y > boxY && poly->vtx[2].y > boxY) {
            if (poly->vtxCount < 4 || poly->vtx[3].y > boxY) {
                return FALSE;
            }
        }
    }

    BOOL found = FALSE;
    FieldMapVtx * v1 = poly->vtx;
    FieldMapVtx * v0 = v1 + poly->vtxCount - 1;

    for (s32 e = poly->vtxCount - 1; e >= 0; e--, v1 = v0, v0--, polyEdges >>= 1) {
        if ((polyEdges & 1) && (minZ < v0->z || minZ < v1->z)) {
            if (v0->x < corners[0][0]) {
                if (v1->x < corners[0][0]) {
                    continue;
                }
            } else if (v0->x > corners[0][3] && v1->x > corners[0][3]) {
                continue;
            }

            if (v0->y < corners[1][0]) {
                if (v1->y < corners[1][0]) {
                    continue;
                }
            } else if (v0->y > corners[1][1] && v1->y > corners[1][1]) {
                continue;
            }

            FieldMapVtx hits[4];
            fx32 edgeDx = v1->x - v0->x;
            fx32 edgeDy = v1->y - v0->y;
            fx32 bestZ = minZ;
            u32 count = 0;
            s32 bestIdx = -1;
            fx32 * b1 = corners[0];
            fx32 * b0 = b1 + 3;
            u32 edgesLeft = boxEdges;

            if (edgesLeft != 0) {
                fx32 bx0;
                fx32 by0;
                fx32 denom;
                fx32 numT;
                FieldMapVtx * out = hits;

                do {
                    if (edgesLeft & 1) {
                        bx0 = b0[0];
                        by0 = b0[4];
                        fx32 bx1 = b1[0];
                        fx32 by1 = b1[4];
                        fx32 boxDx = bx1 - bx0;
                        fx32 boxDy = by1 - by0;
                        denom = FX_Mul(boxDx, edgeDy) - FX_Mul(boxDy, edgeDx);

                        if (denom != 0) {
                            fx32 v0x = v0->x;
                            fx32 v0y = v0->y;
                            fx32 relX = bx0 - v0x;
                            fx32 relY = by0 - v0y;
                            numT = FX_Mul(relY, edgeDx) - FX_Mul(relX, edgeDy);
                            fx32 numU = FX_Mul(relY, boxDx) - FX_Mul(relX, boxDy);

                            if ((denom > 0 && numT >= 0 && numT <= denom && numU >= 0 && numU <= denom) || (denom < 0 && numT <= 0 && denom <= numT && numU <= 0 && denom <= numU)) {
                                out->x = (edgeDx == 0) ? v0x : bx0 + FX_Div(FX_Mul(boxDx, numT), denom);
                                out->y = (edgeDy == 0) ? v0y : by0 + FX_Div(FX_Mul(boxDy, numT), denom);

                                if (minCount == 1 || ((out->x != bx0 || out->y != by0) && (out->x != bx1 || out->y != by1))) {
                                    by0 = FX_Sqrt(FX_Mul(out->x - v0x, out->x - v0x) + FX_Mul(out->y - v0y, out->y - v0y));

                                    if (v0->z != v1->z && by0 != 0) {
                                        fx32 edgeLen = FX_Sqrt(FX_Mul(edgeDx, edgeDx) + FX_Mul(edgeDy, edgeDy));

                                        out->z = (edgeLen == 0) ? v0->z : v0->z + FX_Div(FX_Mul(v1->z - v0->z, by0), edgeLen);
                                    } else {
                                        out->z = v0->z;
                                    }

                                    if (bestZ < out->z) {
                                        bestZ = out->z;
                                        bestIdx = count;
                                    }

                                    count++;
                                    out++;
                                }
                            }
                        }
                    }

                    edgesLeft >>= 1;
                    b1 = b0;
                    b0--;
                } while (edgesLeft != 0);
            }

            if (count >= minCount && bestIdx >= 0) {
                FieldMapVtx * best = &hits[bestIdx];

                minZ = bestZ;
                *outX = best->x;
                found = TRUE;
                *outY = best->y;
                *outZ = bestZ;
            }
        }
    }

    return found;
}

// MATCHED 100%
BOOL clFieldChr::findGroundAtCorners(fx32 corners[2][4], FieldMapPoly * poly, fx32 * outX, fx32 * outY, fx32 * outZ, u32 cornerMask, u32 cornerCount) {
    BOOL found = FALSE;

    if (poly->shape == POLY_SHAPE_0) {
        if (poly->vtx[0].z > *outZ || poly->vtx[1].z > *outZ || poly->vtx[2].z > *outZ) {
            u32 i = 0;
            u32 bit = 1;

            while (i < 4) {
                if (cornerMask & bit) {
                    fx32 height = getPolyHeightAt(poly, corners[0][i], corners[1][i], TRUE);

                    if (*outZ < height) {
                        *outX = corners[0][i];
                        *outY = corners[1][i];
                        *outZ = height;

                        found = TRUE;
                    }
                }

                i++;
                bit <<= 1;
            }
        }

        fx32 edgeX, edgeY, edgeZ;
        if (this->findEdgeCrossing(corners, cornerMaskToBoxEdges[cornerMask], poly, 15, &edgeX, &edgeY, &edgeZ, *outZ, cornerCount)) {
            *outX = edgeX;
            *outY = edgeY;
            *outZ = edgeZ;

            found = TRUE;
        }
    } else {
        u32 j = 0;
        u32 bit = 1;

        while (j < 4) {
            if (cornerMask & bit) {
                *outX = corners[0][j];
                *outY = corners[1][j];
                break;
            }

            j++;
            bit <<= 1;
        }

        *outZ = poly->vtx[0].z;
        found = TRUE;
    }

    return found;
}

// MATCHED 100%
BOOL clFieldChr::findGroundAtVertices(fx32 corners[2][4], FieldMapPoly * poly, fx32 * outX, fx32 * outY, fx32 * outZ, u32 vtxMask, u32 vtxCount) {
    BOOL found = FALSE;

    if (poly->shape == POLY_SHAPE_0) {
        fx32 x;
        fx32 y;
        fx32 z;
        fx32 bestZ = -1;

        switch (vtxCount) {
            case 1:
                switch (vtxMask) {
                    case 1:
                        if (poly->vtx[0].z >= poly->vtx[1].z && poly->vtx[0].z >= poly->vtx[2].z) {
                            x = poly->vtx[0].x;
                            y = poly->vtx[0].y;
                            bestZ = poly->vtx[0].z;
                        } else if (this->findEdgeCrossing(corners, 15, poly, 5, &x, &y, &z, *outZ, 1)) {
                            bestZ = z;
                        }
                        break;

                    case 2:
                        if (poly->vtx[1].z >= poly->vtx[0].z && poly->vtx[1].z >= poly->vtx[2].z) {
                            x = poly->vtx[1].x;
                            y = poly->vtx[1].y;
                            bestZ = poly->vtx[1].z;
                        } else if (this->findEdgeCrossing(corners, 15, poly, 3, &x, &y, &z, *outZ, 1)) {
                            bestZ = z;
                        }
                        break;

                    case 4:
                        if (poly->vtx[2].z >= poly->vtx[0].z && poly->vtx[2].z >= poly->vtx[1].z) {
                            x = poly->vtx[2].x;
                            y = poly->vtx[2].y;
                            bestZ = poly->vtx[2].z;
                        } else if (this->findEdgeCrossing(corners, 15, poly, 6, &x, &y, &z, *outZ, 1)) {
                            bestZ = z;
                        }
                        break;
                }
                break;

            case 2: {
                fx32 hiX;
                fx32 hiY;
                fx32 hiZ;
                u32 edges;

                switch (vtxMask) {
                    case 3:
                        if (poly->vtx[0].z >= poly->vtx[1].z) {
                            hiX = poly->vtx[0].x;
                            hiY = poly->vtx[0].y;
                            hiZ = poly->vtx[0].z;
                            edges = 4;
                        } else {
                            hiX = poly->vtx[1].x;
                            hiY = poly->vtx[1].y;
                            hiZ = poly->vtx[1].z;
                            edges = 2;
                        }

                        z = poly->vtx[2].z;
                        break;

                    case 5:
                        if (poly->vtx[0].z >= poly->vtx[2].z) {
                            hiX = poly->vtx[0].x;
                            hiY = poly->vtx[0].y;
                            hiZ = poly->vtx[0].z;
                            edges = 1;
                        } else {
                            hiX = poly->vtx[2].x;
                            hiY = poly->vtx[2].y;
                            hiZ = poly->vtx[2].z;
                            edges = 2;
                        }

                        z = poly->vtx[1].z;
                        break;

                    case 6:
                        if (poly->vtx[1].z >= poly->vtx[2].z) {
                            hiX = poly->vtx[1].x;
                            hiY = poly->vtx[1].y;
                            hiZ = poly->vtx[1].z;
                            edges = 1;
                        } else {
                            hiX = poly->vtx[2].x;
                            hiY = poly->vtx[2].y;
                            hiZ = poly->vtx[2].z;
                            edges = 4;
                        }

                        z = poly->vtx[0].z;
                        break;
                }

                if (hiZ >= z) {
                    bestZ = hiZ;
                    x = hiX;
                    y = hiY;
                } else if (this->findEdgeCrossing(corners, 15, poly, edges, &x, &y, &z, *outZ, 1)) {
                    bestZ = z;
                }
                break;
            }

            case 3:
                if (poly->vtx[0].z >= poly->vtx[1].z) {
                    if (poly->vtx[0].z >= poly->vtx[2].z) {
                        x = poly->vtx[0].x;
                        y = poly->vtx[0].y;
                        bestZ = poly->vtx[0].z;
                    } else {
                        x = poly->vtx[2].x;
                        y = poly->vtx[2].y;
                        bestZ = poly->vtx[2].z;
                    }
                } else if (poly->vtx[1].z >= poly->vtx[2].z) {
                    x = poly->vtx[1].x;
                    y = poly->vtx[1].y;
                    bestZ = poly->vtx[1].z;
                } else {
                    x = poly->vtx[2].x;
                    y = poly->vtx[2].y;
                    bestZ = poly->vtx[2].z;
                }
                break;
        }

        if (bestZ > *outZ) {
            *outX = x;
            *outY = y;
            *outZ = bestZ;
            found = TRUE;
        }
    } else {
        u32 i = 0;

        while (TRUE) {
            if (vtxMask & 1) {
                *outX = corners[0][i];
                *outY = corners[1][i];
                break;
            }

            i++;
            vtxMask >>= 1;
        }

        *outZ = poly->vtx[0].z;
        found = TRUE;
    }

    return found;
}

// MATCHED 100%
void clFieldChr::pushOutOfWalls(fx32 corners[2][4], s32 maxSteps) {
    BOOL again = TRUE;
    while (again) {
        u32 blocked = this->getBlockedCorners(corners);
        if (blocked == 0 || blocked == 15) {
            break;
        }

        fx32 dx;
        fx32 dy;
        switch (blocked) {
            case 1:
            case 11: {
                dx = dy = FX32_CONST(1);
                break;
            }
            case 2:
            case 7: {
                dx = FX32_CONST(1);
                dy = FX32_CONST(-1);
                break;
            }
            case 4:
            case 14: {
                dx = dy = FX32_CONST(-1);
                break;
            }
            case 8:
            case 13: {
                dx = FX32_CONST(-1);
                dy = FX32_CONST(1);
                break;
            }
            case 9: {
                dx = 0;
                dy = FX32_CONST(1);
                break;
            }
            case 12: {
                dx = FX32_CONST(-1);
                dy = 0;
                break;
            }
            case 6: {
                dx = 0;
                dy = FX32_CONST(-1);
                break;
            }
            case 3: {
                dx = FX32_CONST(1);
                dy = 0;
                break;
            }
            default:
                return;
        }

        if (dx != 0) {
            corners[0][0] += dx;
            corners[0][1] += dx;
            corners[0][2] += dx;
            corners[0][3] += dx;

            this->posX += dx;
        }

        if (dy != 0) {
            corners[1][0] += dy;
            corners[1][1] += dy;
            corners[1][2] += dy;
            corners[1][3] += dy;

            this->posY += dy;
        }

        this->updateMapRange();

        again = (--maxSteps != 0);
    }
}

// MATCHED 100%
u32 clFieldChr::getHighVtxMask(FieldMapPoly * poly, fx32 z, fx32 top) {
    if ((poly->mask & this->polyMask) == 0) {
        return 0;
    }

    if (top <= poly->vtx[0].bottom) {
        return 0;
    }

    u32 mask = 0;
    if (poly->shape == POLY_SHAPE_0) {
        u32 i = 0;
        u32 bit = 1;
        while (i < poly->vtxCount) {
            if (z < poly->vtx[i].z) {
                mask |= bit;
            }

            i++;
            bit <<= 1;
        }

        return mask;
    } else if (!poly->field08_16 && z >= poly->vtx[0].z) {
        return 0;
    } else {
        return (poly->vtxCount == 3) ? 7 : 15;
    }
}


static inline BOOL edgeCanBlockCorner(s32 corner, fx32 toX, fx32 toY, fx32 fromX, fx32 fromY, fx32 v0x, fx32 v0y, fx32 v1x, fx32 v1y) {
    if (toX == fromX || toY == fromY) {
        switch (corner) {
            case 0:
                if ((v0x < toX && v1x <= toX) || (v0x <= toX && v1x < toX) || (v0y < toY && v1y <= toY) || (v0y <= toY && v1y < toY)) {
                    return FALSE;
                }
                break;
            case 1:
                if ((v0x < toX && v1x <= toX) || (v0x <= toX && v1x < toX) || (v0y > toY && v1y >= toY) || (v0y >= toY && v1y > toY)) {
                    return FALSE;
                }
                break;
            case 2:
                if ((v0x > toX && v1x >= toX) || (v0x >= toX && v1x > toX) || (v0y > toY && v1y >= toY) || (v0y >= toY && v1y > toY)) {
                    return FALSE;
                }
                break;
            case 3:
                if ((v0x > toX && v1x >= toX) || (v0x >= toX && v1x > toX) || (v0y < toY && v1y <= toY) || (v0y <= toY && v1y < toY)) {
                    return FALSE;
                }
                break;
        }
    }

    return TRUE;
}

// MATCHED 100%
void clFieldChr::collideWalls(fx32 corners[2][4]) {
    fx32 prevCorners[2][4];

    prevCorners[0][0] = prevCorners[0][1] = this->prevX + this->mapBoxLeft;
    prevCorners[0][3] = prevCorners[0][2] = this->prevX + this->mapBoxRight;
    prevCorners[1][0] = prevCorners[1][3] = this->prevY + this->mapBoxTop;
    prevCorners[1][1] = prevCorners[1][2] = this->prevY + this->mapBoxBottom;

    for (s32 pass = 0; pass < 2; pass++) {
        fx32 hitPos[2][4];
        fx32 hitEdge[4][4];
        u32 hitCount = 0;
        u8 hitAttrs[4] = {0};

        u32 hitMask = hitCount;
        s32 moveDir;

        if (this->posX < this->prevX) {
            if (this->posY < this->prevY) {
                moveDir = 7;
            } else if (this->posY > this->prevY) {
                moveDir = 5;
            } else {
                moveDir = 6;
            }
        } else if (this->posX > this->prevX) {
            if (this->posY < this->prevY) {
                moveDir = 1;
            } else if (this->posY > this->prevY) {
                moveDir = 3;
            } else {
                moveDir = 2;
            }
        } else {
            if (this->posY < this->prevY) {
                moveDir = 0;
            } else if (this->posY > this->prevY) {
                moveDir = 4;
            } else {
                moveDir = 8;
            }
        }

        const s8 * cornerList = moveDirCorners[moveDir];
        fx32 z = this->posZ;
        fx32 prevZ = this->prevZ;

        if (this->field2f8_3) {
            z -= this->altitude;
            prevZ -= this->prevAltitude;
        }

        s32 outside = -1;

        for (s32 n = 0; n < 4; n++) {
            s32 corner = cornerList[n];

            if (corner < 0) {
                break;
            }

            fx32 toX = corners[0][corner];
            fx32 toY = corners[1][corner];
            fx32 fromX = prevCorners[0][corner];
            fx32 fromY = prevCorners[1][corner];
            FieldMapPoly * poly = this->firstPoly;

            while (poly->vtx[0].x < this->polyEndX) {
                fx32 * edgeOut = hitEdge[corner];

                if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && poly->minY <= this->sweepBottom && poly->maxY >= this->sweepTop && (poly->mask & this->polyMask)) {
                    u8 edgeMask = 0;

                    if (poly->field08_16) {
                        if (this->posZ + this->mapBoxHeight > poly->vtx[0].bottom) {
                            edgeMask = (poly->shape == POLY_SHAPE_1) ? 7 : 15;
                        }
                    } else {
                        edgeMask = this->field2f8_3 ? poly->field00_10 : poly->wallEdges;

                        if (poly->shape == POLY_SHAPE_0) {
                            if (this->posZ < poly->vtx[0].z && this->posZ < poly->vtx[1].z &&
                                (poly->vtx[0].x == poly->vtx[1].x || poly->vtx[0].y == poly->vtx[1].y)) {
                                edgeMask |= 1;
                            }

                            if (this->posZ < poly->vtx[1].z && this->posZ < poly->vtx[2].z &&
                                (poly->vtx[1].x == poly->vtx[2].x || poly->vtx[1].y == poly->vtx[2].y)) {
                                edgeMask |= 2;
                            }

                            if (this->posZ < poly->vtx[2].z && this->posZ < poly->vtx[0].z &&
                                (poly->vtx[2].x == poly->vtx[0].x || poly->vtx[2].y == poly->vtx[0].y)) {
                                edgeMask |= 4;
                            }
                        } else if (this->posZ < poly->vtx[0].z) {
                            edgeMask = (poly->shape == POLY_SHAPE_1) ? 7 : 15;
                        }
                    }

                    if (edgeMask != 0) {
                        FieldMapVtx * v0 = &poly->vtx[0];
                        FieldMapVtx * v1 = &poly->vtx[1];
                        u8 sideMask = !this->field2f8_3 ? poly->field00_14 : ((poly->shape != POLY_SHAPE_0 && !poly->field08_16 && poly->vtx[0].z == z) ? poly->field00_18 : 0);
                        u32 edge = 0;

                        while (edgeMask != 0) {
                            if (edgeMask & 1) {
                                fx32 v1y;
                                fx32 v0y;
                                fx32 v1x;
                                fx32 v0x;

                                v1y = v1->y;
                                v1x = v1->x;
                                v0y = v0->y;
                                v0x = v0->x;

                                if (edgeCanBlockCorner(corner, toX, toY, fromX, fromY, v0x, v0y, v1x, v1y)) {
                                    fx32 ix;
                                    fx32 iy;
                                    s32 kind;

                                    if (poly->field08_16 || (sideMask & 1)) {
                                        kind = this->intersectSegments(fromX, toX, fromY, toY, 0, 0, this->mapBoxHeight, v0x, v1x, v0y, v1y, 0, 0, 0, &ix, &iy);
                                    } else {
                                        kind = this->intersectSegments(fromX, toX, fromY, toY, prevZ, z, this->mapBoxHeight, v0x, v1x, v0y, v1y, v0->z, v1->z, v0->bottom, &ix, &iy);
                                    }

                                    if (kind > 0) {
                                        BOOL nearer = FALSE;

                                        if ((hitMask & (1 << corner)) == 0) {
                                            nearer = TRUE;
                                        } else if (FX_Mul(hitPos[0][corner] - fromX, hitPos[0][corner] - fromX) + FX_Mul(hitPos[1][corner] - fromY, hitPos[1][corner] - fromY) > FX_Mul(ix - fromX, ix - fromX) + FX_Mul(iy - fromY, iy - fromY)) {
                                            nearer = TRUE;
                                        }

                                        if (nearer) {
                                            BOOL blocks = FALSE;

                                            if (kind == 1) {
                                                fx32 cross = FX_MUL(v1->x - v0->x, toY - v1->y) - FX_Mul(v1->y - v0->y, toX - v1->x);
                                                s32 sign = (cross > 0) ? 1 : ((cross < 0) ? -1 : 0);
                                                u32 inward = sideMask & 1;

                                                if ((inward && sign > 0) || (!inward && sign < 0)) {
                                                    blocks = TRUE;
                                                }
                                            } else {
                                                s32 cls = classifyPointInPoly(poly, toX, toY, 15);
                                                u32 inward = sideMask & 1;

                                                if ((inward && cls == outside) || (!inward && cls != outside && (cls & 0xf))) {
                                                    blocks = TRUE;
                                                }

                                                if (blocks && ((fromX == v0->x && fromY == v0->y) || (fromX == v1->x && fromY == v1->y)) && !poly->field08_16 && inward != 0 &&
                                                    FX_Mul(toX - fromX, v1->y - v0->y) > FX_Mul(v1->x - v0->x, toY - fromY)) {
                                                    blocks = FALSE;
                                                }
                                            }

                                            if (blocks) {
                                                hitPos[0][corner] = ix;
                                                hitPos[1][corner] = iy;

                                                edgeOut[0] = v0->x;

                                                hitMask |= 1 << corner;
                                                hitCount++;

                                                edgeOut[2] = v1->x;
                                                edgeOut[1] = v0->y;
                                                edgeOut[3] = v1->y;

                                                hitAttrs[corner] = poly->attrs;

                                                break;
                                            }
                                        }
                                    }
                                }
                            }

                            v0++;

                            if (edge == poly->vtxCount - 2) {
                                v1 = &poly->vtx[0];
                            } else {
                                v1++;
                            }

                            edge++;
                            edgeMask >>= 1;
                            sideMask >>= 1;
                        }

                        if (hitMask & (1 << corner)) {
                            break;
                        }
                    }
                }

                if (poly->last) {
                    break;
                }

                poly++;
            }
        }

        if (hitMask == 0) {
            return;
        }

        if (pass == 0 || this->resolveOn) {
            if (pass == 0) {
                if ((hitMask & 9) == 9) {
                    this->mapContact |= MAP_CONTACT_TOP;
                    this->wallAttrs |= hitAttrs[0] | hitAttrs[3];
                }

                if ((hitMask & 0xc) == 0xc) {
                    this->mapContact |= MAP_CONTACT_RIGHT;
                    this->wallAttrs |= hitAttrs[3] | hitAttrs[2];
                }

                if ((hitMask & 6) == 6) {
                    this->mapContact |= MAP_CONTACT_BOTTOM;
                    this->wallAttrs |= hitAttrs[1] | hitAttrs[2];
                }

                if ((hitMask & 3) == 3) {
                    this->mapContact |= MAP_CONTACT_LEFT;
                    this->wallAttrs |= hitAttrs[0] | hitAttrs[1];
                }

                if (this->mapContact == 0) {
                    if ((hitMask & 1) == 1) {
                        this->mapContact |= MAP_CONTACT_TOP | MAP_CONTACT_LEFT;
                        this->wallAttrs |= hitAttrs[0];
                    }

                    if ((hitMask & 2) == 2) {
                        this->mapContact |= MAP_CONTACT_BOTTOM | MAP_CONTACT_LEFT;
                        this->wallAttrs |= hitAttrs[1];
                    }

                    if ((hitMask & 4) == 4) {
                        this->mapContact |= MAP_CONTACT_RIGHT | MAP_CONTACT_BOTTOM;
                        this->wallAttrs |= hitAttrs[2];
                    }

                    if ((hitMask & 8) == 8) {
                        this->mapContact |= MAP_CONTACT_TOP | MAP_CONTACT_RIGHT;
                        this->wallAttrs |= hitAttrs[3];
                    }
                }
            }

            fx32 bestDist = -1;
            s32 bestCorner = -1;

            for (s32 n = 0; n < 4; n++) {
                s32 corner = cornerList[n];

                if (corner < 0) {
                    break;
                }

                if (hitMask & (1 << corner)) {
                    fx32 dist = FX_Mul(hitPos[0][corner] - corners[0][corner], hitPos[0][corner] - corners[0][corner]) + FX_Mul(hitPos[1][corner] - corners[1][corner], hitPos[1][corner] - corners[1][corner]);

                    if (bestDist < dist) {
                        bestDist = dist;
                        bestCorner = corner;
                    }
                }
            }

            fx32 newX = hitPos[0][bestCorner];
            this->wallHitX = newX;
            fx32 newY = hitPos[1][bestCorner];
            this->wallHitY = newY;

            if (!this->resolveOn) {
                return;
            }

            switch (bestCorner) {
                case 0:
                    newX -= this->mapBoxLeft;
                    newY -= this->mapBoxTop;
                    break;
                case 1:
                    newX -= this->mapBoxLeft;
                    newY -= this->mapBoxBottom;
                    break;
                case 2:
                    newX -= this->mapBoxRight;
                    newY -= this->mapBoxBottom;
                    break;
                case 3:
                    newX -= this->mapBoxRight;
                    newY -= this->mapBoxTop;
                    break;
            }

            u16 moveAngle = FX_Atan2Idx(this->posY - this->prevY, this->posX - this->prevX);
            u16 edgeAngle = FX_Atan2Idx(hitEdge[bestCorner][3] - hitEdge[bestCorner][1], hitEdge[bestCorner][2] - hitEdge[bestCorner][0]);

            if (edgeAngle & 0x3fff) {
                newX -= FX_CosIdx(moveAngle);
                newY -= FX_SinIdx(moveAngle);
            }

            u16 rel = moveAngle - edgeAngle + 0x1000;

            if (pass != 1) {
                if ((rel >= 0x4000 && rel < 0x6000) || (rel >= 0xc000 && rel < 0xe000)) {
                    if (hitCount == 1 && this->field2f8_21 && !(moveAngle & 0x3fff) && (rel == 0x5000 || rel == 0xd000) && this->prevGroundPoly != NULL &&
                        (this->prevGroundPoly->shape != POLY_SHAPE_0 || (this->prevGroundPoly->vtx[0].z <= this->posZ && this->prevGroundPoly->vtx[1].z <= this->posZ && this->prevGroundPoly->vtx[2].z <= this->posZ))) {
                        fx32 speed = this->getMoveSpeed();

                        switch (moveAngle) {
                            case 0:
                                newY += (hitMask & 8) ? speed : -speed;
                                break;
                            case 0x4000:
                                newX += (hitMask & 4) ? -speed : speed;
                                break;
                            case 0x8000:
                                newY += (hitMask & 2) ? -speed : speed;
                                break;
                            case 0xc000:
                                newX += (hitMask & 1) ? speed : -speed;
                                break;
                        }
                    }
                } else {
                    fx32 endX;
                    fx32 endY;

                    if (rel >= 0x6000 && rel < 0xc000) {
                        endX = hitEdge[bestCorner][0];
                        endY = hitEdge[bestCorner][1];
                    } else {
                        endX = hitEdge[bestCorner][2];
                        endY = hitEdge[bestCorner][3];
                    }

                    fx32 alongX = endX - this->wallHitX;
                    fx32 alongY = endY - this->wallHitY;

                    if (alongX != 0 || alongY != 0) {
                        fx32 remaining = FX_Sqrt(FX_Mul(this->posX - newX, this->posX - newX) + FX_Mul(this->posY - newY, this->posY - newY));
                        u16 alongAngle = FX_Atan2Idx(alongY, alongX);
                        fx32 slide = FX_Mul(remaining, FX32_CONST(0.75));

                        newX += FX_Mul(slide, FX_CosIdx(alongAngle));
                        newY += FX_Mul(slide, FX_SinIdx(alongAngle));
                    }
                }
            }

            if ((this->posX > this->prevX && newX < this->prevX) || (this->posX < this->prevX && newX > this->prevX)) {
                newX = this->prevX;
            }

            if ((this->posY > this->prevY && newY < this->prevY) || (this->posY < this->prevY && newY > this->prevY)) {
                newY = this->prevY;
            }

            u32 contactX = this->chrContact;

            if (!((contactX & 8) && newX < this->prevX) && !((contactX & 2) && newX > this->prevX)) {
                this->posX = newX;
            }

            u32 contactY = this->chrContact;

            if (!((contactY & 1) && newY < this->prevY) && !((contactY & 4) && newY > this->prevY)) {
                this->posY = newY;
            }

            corners[0][0] = corners[0][1] = this->posX + this->mapBoxLeft;
            corners[0][3] = corners[0][2] = this->posX + this->mapBoxRight;
            corners[1][0] = corners[1][3] = this->posY + this->mapBoxTop;
            corners[1][1] = corners[1][2] = this->posY + this->mapBoxBottom;

            this->updateMapRange();
        }
    }
}

// MATCHED 100%
fx32 clFieldChr::getMoveSpeed() { return this->moveSpeed; }

// MATCHED 100%
void clFieldChr::collideWallCorners(fx32 corners[2][4]) {
    FieldMapPoly * poly = this->firstPoly;

    while (poly->vtx[0].x < this->polyEndX) {
        if (poly->wallEdges != 0 && (poly->mask & this->polyMask) &&
            poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && poly->minY <= this->sweepBottom && poly->maxY >= this->sweepTop) {

            u32 highMask = this->getHighVtxMask(poly, this->posZ, this->posZ + this->mapBoxHeight);
            if (highMask != 0) {
                u32 adjacency = (this->prevGroundPoly != NULL && this->prevGroundPoly->field00_1) ? this->getPolyAdjacency(this->prevGroundPoly, poly) : 0;

                if (adjacency <= 1) {
                    u32 i = 0;
                    u32 vtxCount = poly->vtxCount;
                    const u8 * edgeBits = (vtxCount == 3) ? triVtxEdgeBits : quadVtxEdgeBits;

                    while (i < vtxCount) {
                        if ((highMask & (1 << i)) && (edgeBits[i] & poly->wallEdges)) {
                            fx32 vx = poly->vtx[i].x;
                            fx32 vy = poly->vtx[i].y;

                            if (vx > corners[0][0] && vx < corners[0][2] && vy > corners[1][0] && vy < corners[1][2]) {
                                fx32 movedX = vx + this->posX - this->prevX;
                                fx32 movedY = vy + this->posY - this->prevY;
                                fx32 bottom = poly->vtx[i].bottom;
                                fx32 top = !poly->field08_16 ? poly->vtx[i].z : FX32_MAX;
                                fx32 hit;

                                u32 edge = 0;
                                while (edge < 4 && !this->intersectSegments(corners[0][edge], corners[0][(edge + 1) & 3], corners[1][edge], corners[1][(edge + 1) & 3], this->posZ, this->posZ, this->mapBoxHeight, vx, movedX, vy, movedY, top, top, bottom, &hit, &hit)) {
                                    edge++;
                                }

                                this->wallHitX = vx;
                                this->wallHitY = vy;

                                switch (edge) {
                                    case 0:
                                        this->mapContact |= MAP_CONTACT_LEFT;

                                        if (this->resolveOn) {
                                            this->posY = this->prevY;
                                            this->posX = vx - this->mapBoxLeft;
                                        }
                                        break;
                                    case 1:
                                        this->mapContact |= MAP_CONTACT_BOTTOM;

                                        if (this->resolveOn) {
                                            this->posX = this->prevX;
                                            this->posY = vy - this->mapBoxBottom;
                                        }
                                        break;
                                    case 2:
                                        this->mapContact |= MAP_CONTACT_RIGHT;

                                        if (this->resolveOn) {
                                            this->posY = this->prevY;
                                            this->posX = vx - this->mapBoxRight;
                                        }
                                        break;
                                    case 3:
                                        this->mapContact |= MAP_CONTACT_TOP;

                                        if (this->resolveOn) {
                                            this->posX = this->prevX;
                                            this->posY = vy - this->mapBoxTop;
                                        }
                                        break;
                                    default:
                                        if (this->resolveOn) {
                                            this->posX = this->prevX;
                                            this->posY = this->prevY;
                                        }
                                        break;
                                }

                                if (this->resolveOn) {
                                    corners[0][0] = corners[0][1] = this->posX + this->mapBoxLeft;
                                    corners[0][3] = corners[0][2] = this->posX + this->mapBoxRight;
                                    corners[1][0] = corners[1][3] = this->posY + this->mapBoxTop;
                                    corners[1][1] = corners[1][2] = this->posY + this->mapBoxBottom;
                                }

                                this->wallAttrs |= poly->attrs;
                                return;
                            }
                        }

                        i++;
                    }
                }
            }
        }

        if (poly->last) {
            break;
        }

        poly++;
    }
}

// MATCHED 100%
u32 clFieldChr::intersectSegments(fx32 ax0, fx32 ax1, fx32 ay0, fx32 ay1, fx32 az0, fx32 az1, fx32 aHeight, fx32 bx0, fx32 bx1, fx32 by0, fx32 by1, fx32 bz0, fx32 bz1, fx32 bBottom, fx32 * outX, fx32 * outY) {
    if ((ax1 == bx0 && ay1 == by0) || (ax1 == bx1 && ay1 == by1)) {
        return 0;
    }

    fx32 aDx = ax1 - ax0;
    fx32 aDy = ay1 - ay0;
    fx32 bDx = bx1 - bx0;
    fx32 bDy = by1 - by0;
    fx32 denom = FX_Mul(aDx, bDy) - FX_Mul(aDy, bDx);

    if (denom == 0) {
        return 0;
    }

    if (ax0 == bx0 && ay0 == by0) {
        if ((az0 != 0 || az1 != 0 || bz0 != 0 || bz1 != 0) && (bz0 <= az0 || bBottom >= az0 + aHeight)) {
            return 0;
        }

        *outX = ax0;
        *outY = ay0;
        return 2;
    }

    if (ax0 == bx1 && ay0 == by1) {
        if ((az0 != 0 || az1 != 0 || bz0 != 0 || bz1 != 0) && (bz1 <= az0 || bBottom >= az0 + aHeight)) {
            return 0;
        }

        *outX = ax0;
        *outY = ay0;
        return 2;
    }

    fx32 relX = ax0 - bx0;
    fx32 relY = ay0 - by0;
    fx32 hitY = FX_Mul(relY, bDx) - FX_Mul(relX, bDy);
    fx32 numU = FX_Mul(relY, aDx) - FX_Mul(relX, aDy);

    if (denom > 0) {
        if (hitY < 0 || hitY > denom || numU < 0 || numU > denom) {
            return 0;
        }
    } else if (hitY > 0 || hitY < denom || numU > 0 || numU < denom) {
        return 0;
    }

    fx32 hitX = (bDx == 0) ? bx0 : ax0 + FX_Div(FX_Mul(aDx, hitY), denom);
    hitY = (bDy == 0) ? by0 : ay0 + FX_Div(FX_Mul(aDy, hitY), denom);

    if (az0 != 0 || az1 != 0 || bz0 != 0 || bz1 != 0) {
        fx32 dist = FX_Sqrt(FX_Mul(hitX - ax0, hitX - ax0) + FX_Mul(hitY - ay0, hitY - ay0));

        if (dist != 0) {
            fx32 len = FX_Sqrt(FX_Mul(aDx, aDx) + FX_Mul(aDy, aDy));

            if (len != 0) {
                az0 += FX_Div(FX_Mul(az1 - az0, dist), len);
            }
        }

        dist = FX_Sqrt(FX_Mul(hitX - bx0, hitX - bx0) + FX_Mul(hitY - by0, hitY - by0));

        if (dist != 0) {
            fx32 len = FX_Sqrt(FX_Mul(bDx, bDx) + FX_Mul(bDy, bDy));

            if (len != 0) {
                bz0 += FX_Div(FX_Mul(bz1 - bz0, dist), len);
            }
        }

        if (bz0 <= az0 || bBottom >= az0 + aHeight) {
            return 0;
        }
    }

    *outX = hitX;
    *outY = hitY;
    return 1;
}

// MATCHED 100%
void clFieldChr::getPolySideSpan(FieldMapPoly * poly, fx32 * outX0, fx32 * outX1, fx32 * outZ0, fx32 * outZ1, fx32 * outBottom) {
    if (poly->vtx[0].x < poly->vtx[1].x) {
        *outX0 = poly->vtx[0].x;
        *outZ0 = poly->vtx[0].z;
        *outX1 = poly->vtx[1].x;
        *outZ1 = poly->vtx[1].z;
    } else if (poly->vtx[0].x > poly->vtx[1].x) {
        *outX0 = poly->vtx[1].x;
        *outZ0 = poly->vtx[1].z;
        *outX1 = poly->vtx[0].x;
        *outZ1 = poly->vtx[0].z;
    } else if (poly->vtx[0].x < poly->vtx[2].x) {
        *outX0 = poly->vtx[0].x;
        *outZ0 = poly->vtx[0].z;
        *outX1 = poly->vtx[2].x;
        *outZ1 = poly->vtx[2].z;
    } else if (poly->vtx[0].x > poly->vtx[2].x) {
        *outX0 = poly->vtx[2].x;
        *outZ0 = poly->vtx[2].z;
        *outX1 = poly->vtx[0].x;
        *outZ1 = poly->vtx[0].z;
    }

    *outBottom = poly->vtx[0].bottom;
}

// MATCHED 100%
s16 clFieldChr::findSideWallEdge(FieldMapPoly * poly, fx32 dx, fx32 * outX, fx32 * outZ, fx32 * outBottom) {
    u32 lo, hi;

    if (poly->vtx[0].x < poly->vtx[1].x) {
        lo = 0;
        hi = 1;
    } else if (poly->vtx[0].x > poly->vtx[1].x) {
        lo = 1;
        hi = 0;
    } else if (poly->vtx[0].x < poly->vtx[2].x) {
        lo = 0;
        hi = 2;
    } else if (poly->vtx[0].x > poly->vtx[2].x) {
        lo = 2;
        hi = 0;
    }

    u32 edges;
    fx32 edgeX;

    if (dx > 0) {
        if (poly->vtx[lo].x >= this->posX + this->mapBoxRight) {
            return -1;
        }

        if (poly->vtx[lo].x < this->prevX + this->mapBoxRight) {
            if (poly->vtx[hi].x < this->prevX + this->mapBoxRight || poly->vtx[hi].x >= this->posX + this->mapBoxRight) {
                return -1;
            }

            edges = this->field2f8_3 ? (poly->field00_18 | 0x40) : (poly->field00_14 | 0x80);

            edgeX = poly->vtx[hi].x;
            *outZ = poly->vtx[hi].z;
        } else {
            edges = this->field2f8_3 ? poly->field00_10 : poly->wallEdges;

            edgeX = poly->vtx[lo].x;
            *outZ = poly->vtx[lo].z;
        }
    } else {
        if (poly->vtx[hi].x <= this->posX + this->mapBoxLeft) {
            return -1;
        }

        if (poly->vtx[hi].x > this->prevX + this->mapBoxLeft) {
            if (poly->vtx[lo].x > this->prevX + this->mapBoxLeft || poly->vtx[lo].x <= this->posX + this->mapBoxLeft) {
                return -1;
            }

            edges = this->field2f8_3 ? (poly->field00_18 | 0x40) : (poly->field00_14 | 0x80);

            edgeX = poly->vtx[lo].x;
            *outZ = poly->vtx[lo].z;
        } else {
            edges = this->field2f8_3 ? poly->field00_10 : poly->wallEdges;

            edgeX = poly->vtx[hi].x;
            *outZ = poly->vtx[hi].z;
        }
    }

    *outX = edgeX;
    *outBottom = poly->vtx[0].bottom;

    FieldMapVtx * cur = poly->vtx;
    FieldMapVtx * prev = poly->vtx + poly->vtxCount - 1;
    s32 i = poly->vtxCount - 1;

    while (i >= 0) {
        if (prev->x == edgeX && cur->x == edgeX) {
            return ((1 << i) | 0xc0) & edges;
        }

        cur = prev;
        prev--;
        i--;
    }

    return -1;
}

// MATCHED 100%
void clFieldChr::resolveGroundSide(fx32 left, fx32 right, s32 prevLeft, s32 prevRight, u32 force) {
    fx32 top;
    FieldMapPoly * poly = this->firstPoly;

    if (poly == NULL) {
        return;
    }

    top = this->posZ + this->mapBoxHeight;

    if (force != 0 || (this->altitude > 0 && this->posZ > this->prevZ)) {
        while (poly->vtx[0].x < this->polyEndX) {
            if (poly->field00_1 == 1 && poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && (poly->mask & this->polyMask) &&
                poly->vtx[0].bottom <= top && poly->vtx[0].bottom > this->posZ && !poly->field08_22) {
                fx32 x0;
                fx32 x1;
                fx32 z0;
                fx32 z1;
                fx32 bottom;
                this->getPolySideSpan(poly, &x0, &x1, &z0, &z1, &bottom);

                if (x0 < right && x1 > left) {
                    this->mapContact |= MAP_CONTACT_CEILING;

                    if (this->resolveOn) {
                        bottom -= this->posZ + this->mapBoxHeight;
                        this->posZ += bottom;
                        this->altitude += bottom;

                        if (this->airborne && this->jumpVel > 0) {
                            this->jumpVel = -this->jumpVel;
                        }
                    }
                }
            }

            poly++;
        }
    }

    FieldMapPoly * groundPoly = NULL;
    fx32 groundZ = -1;

    this->findGroundPolySide(left, right, &groundZ, &groundPoly);

    if (prevLeft > FX32_MIN && groundPoly != NULL) {
        FieldMapPoly * prevPoly = NULL;
        fx32 prevZ = -1;

        this->findGroundPolySide(prevLeft, prevRight, &prevZ, &prevPoly);

        if (prevZ != -1 && prevZ < groundZ && this->getPolyAdjacency(groundPoly, prevPoly) <= 1) {
            groundZ = prevZ;
            groundPoly = prevPoly;
            this->needPushOut = 1;
        }
    }

    this->groundX = this->posX + (this->posX < this->prevX ? this->mapBoxLeft : this->mapBoxRight);
    this->groundY = this->posY;
    this->groundPoly = groundPoly;

    if (groundZ >= 0) {
        if (groundZ > this->posZ) {
            this->mapContact |= MAP_CONTACT_LANDED;

            if (this->resolveOn) {
                this->posZ = groundZ;
            }

            this->altitude = this->posZ - groundZ;
        } else if (this->field310_4 && !this->airborne && this->prevCarrierId < 0) {
            fx32 dist = this->posZ - groundZ;

            if (dist > FX32_CONST(6)) {
                this->altitude = dist;
                this->startJump(0, -1, -1);
                this->fell = 1;
            } else {
                this->mapContact |= MAP_CONTACT_LANDED;
                this->posZ = groundZ;
                this->altitude = 0;
            }
        } else {
            this->altitude = this->posZ - groundZ;

            if (groundZ == this->posZ) {
                if (this->prevZ > this->posZ) {
                    this->mapContact |= MAP_CONTACT_LANDED;
                }

                this->endJump();
            }
        }
    }
}

// MATCHED 100%
void clFieldChr::findGroundPolySide(fx32 left, fx32 right, fx32 * outZ, FieldMapPoly ** outPoly) {
    FieldMapPoly * poly = this->firstPoly;
    fx32 top = this->posZ + this->mapBoxHeight;

    while (poly->vtx[0].x < this->polyEndX) {
        if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && (poly->mask & this->polyMask) &&
            (!poly->field08_22 || this->prevZ >= poly->vtx[0].z)) {
            fx32 x0;
            fx32 x1;
            fx32 z0;
            fx32 z1;
            fx32 bottom;

            this->getPolySideSpan(poly, &x0, &x1, &z0, &z1, &bottom);

            if (x0 < right && x1 > left && bottom < top) {
                if (poly->shape == POLY_SHAPE_0) {
                    fx32 z;
                    if (z0 > z1) {
                        z = (left >= x0) ? z0 + FX_Mul(z1 - z0, FX_Div(left - x0, x1 - x0)) : -1;
                    } else {
                        z = (right <= x1) ? z0 + FX_Mul(z1 - z0, FX_Div(right - x0, x1 - x0)) : -1;
                    }

                    if (z > *outZ) {
                        *outZ = z;
                        *outPoly = poly;
                    }
                } else if (z0 > *outZ) {
                    *outZ = z0;
                    *outPoly = poly;
                }
            }
        }

        if (poly->last) {
            return;
        }

        poly++;
    }
}

// MATCHED 100%
void clFieldChr::pushOutOfWallsSide(fx32 left, fx32 right) {
    fx32 top;
    FieldMapPoly * poly = this->firstPoly;

    if (poly != NULL) {
        top = this->posZ + this->mapBoxHeight;

        while (poly->vtx[0].x < this->polyEndX) {
            if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && (poly->mask & this->polyMask) && !poly->field08_22) {
                fx32 x0;
                fx32 x1;
                fx32 z0;
                fx32 z1;
                fx32 bottom;

                this->getPolySideSpan(poly, &x0, &x1, &z0, &z1, &bottom);

                if (x0 < right && x1 > left) {
                    if (poly->shape == POLY_SHAPE_0) {
                        if (bottom < this->posZ) {
                            if (z0 > this->posZ || z1 > this->posZ) {
                                fx32 edgeX = x0 + MATH_ABS(FX_Mul(x1 - x0, FX_Div(this->posZ - z0, z1 - z0)));

                                if (z0 > z1) {
                                    fx32 newX = edgeX - this->mapBoxLeft;

                                    if (this->posX < newX) {
                                        this->posX = newX;
                                        this->updateMapRange();
                                        return;
                                    }
                                } else {
                                    fx32 newX = edgeX - this->mapBoxRight;

                                    if (this->posX > newX) {
                                        this->posX = newX;
                                        this->updateMapRange();
                                        return;
                                    }
                                }
                            }
                        } else if (bottom < top) {
                            if (x0 < left) {
                                if (x1 < right) {
                                    this->posX = x1 - this->mapBoxLeft;
                                    this->updateMapRange();
                                    return;
                                }
                            } else if (x1 > right) {
                                this->posX = x0 - this->mapBoxRight;
                                this->updateMapRange();
                                return;
                            }
                        }
                    } else if ((bottom < this->posZ && z0 > this->posZ) || (bottom < top && z0 > top)) {
                        if (x0 < left) {
                            if (x1 < right) {
                                this->posX = x1 - this->mapBoxLeft;
                                this->updateMapRange();
                                return;
                            }
                        } else if (x1 > right) {
                            this->posX = x0 - this->mapBoxRight;
                            this->updateMapRange();
                            return;
                        }
                    }
                }
            }

            if (poly->last) {
                break;
            }

            poly++;
        }
    }
}

// MATCHED 100%
void clFieldChr::collideWallsSide() {
    fx32 z;
    fx32 prevZ;
    fx32 dx;
    FieldMapPoly * poly = this->firstPoly;

    if (poly == NULL) {
        return;
    }

    z = this->posZ;
    prevZ = this->prevZ;

    if (this->field2f8_3) {
        z -= this->altitude;
        prevZ -= this->prevAltitude;
    }

    dx = this->posX - this->prevX;
    fx32 top = z + this->mapBoxHeight;
    fx32 boxEdge = (dx > 0) ? this->mapBoxRight : this->mapBoxLeft;
    u32 contact = (dx > 0) ? MAP_CONTACT_RIGHT : MAP_CONTACT_LEFT;

    while (poly->vtx[0].x < this->polyEndX) {
        if (poly->minX <= this->sweepRight && poly->maxX >= this->sweepLeft && (poly->mask & this->polyMask) && !poly->field08_22) {
            fx32 hitX;
            fx32 hitZ;
            fx32 bottom;
            s16 edges = this->findSideWallEdge(poly, dx, &hitX, &hitZ, &bottom);

            if (edges != -1 && edges != 0x80 && edges != 0x40 &&
                ((edges & 0x80) || ((edges & 0x40) && hitZ == z) || (z < hitZ && top > bottom && prevZ < hitZ))) {
                this->mapContact |= contact;

                if (this->resolveOn) {
                    this->posX = hitX - boxEdge;
                    dx = this->posX - this->prevX;
                    this->updateMapRange();
                }

                this->wallAttrs |= poly->attrs;
                this->wallHitX = hitX;
                this->wallHitY = this->posY;
            }
        }

        if (poly->last) {
            break;
        }

        poly++;
    }
}

// MATCHED 100%
s32 classifyPointInPoly(FieldMapPoly * poly, fx32 x, fx32 y, s32 edgeMask) {
    FieldMapVtx * v = poly->vtx;
    u32 i = 0;
    u32 vtxCount = poly->vtxCount;

    while (i < vtxCount) {
        if (v->x == x && v->y == y) {
            return 1 << (i + 28);
        }

        i++;
        v++;
    }

    u32 shape = poly->shape;
    fx32 x0 = poly->vtx[0].x;
    fx32 y0 = poly->vtx[0].y;

    if (shape == POLY_SHAPE_3) {
        fx32 side = poly->vtx[2].x;
        fx32 y2 = poly->vtx[2].y;

        if (x0 > x || y0 > y || side < x || y2 < y) {
            return -1;
        }

        if (x0 == x) {
            return (edgeMask & 1) ? 0x10000001 : -1;
        }

        if (y2 == y) {
            return (edgeMask & 2) ? 0x20000001 : -1;
        }

        if (side == x) {
            return (edgeMask & 4) ? 0x40000001 : -1;
        }

        if (y0 == y) {
            return (edgeMask & 8) ? 0x80000001 : -1;
        }

        return 2;
    }

    fx32 x1 = poly->vtx[1].x;
    fx32 y1 = poly->vtx[1].y;
    fx32 side = FX_Mul(x1 - x0, y - y1) - FX_Mul(y1 - y0, x - x1);
    side = (side > 0) ? 1 : ((side < 0) ? -1 : 0);
    s32 result = 2;

    if (side > 0) {
        return -1;
    }

    if (side == 0) {
        if (!(edgeMask & 1)) {
            return -1;
        }

        result = 0x10000001;
    }

    fx32 x2 = poly->vtx[2].x;
    fx32 y2 = poly->vtx[2].y;

    side = FX_Mul(x2 - x1, y - y2) - FX_Mul(y2 - y1, x - x2);
    side = (side > 0) ? 1 : ((side < 0) ? -1 : 0);

    if (side > 0) {
        return -1;
    }

    if (side == 0) {
        if (!(edgeMask & 2)) {
            return -1;
        }

        result = 0x20000001;
    }

    if (shape <= 1) {
        side = FX_Mul(x0 - x2, y - y0) - FX_Mul(y0 - y2, x - x0);
        side = (side > 0) ? 1 : ((side < 0) ? -1 : 0);

        if (side > 0) {
            return -1;
        }

        if (side == 0) {
            result = (edgeMask & 4) ? 0x40000001 : -1;
        }

        return result;
    }

    fx32 x3 = poly->vtx[3].x;
    fx32 y3 = poly->vtx[3].y;

    side = FX_Mul(x3 - x2, y - y3) - FX_Mul(y3 - y2, x - x3);
    side = (side > 0) ? 1 : ((side < 0) ? -1 : 0);

    if (side > 0) {
        return -1;
    }

    if (side == 0) {
        if (!(edgeMask & 4)) {
            return -1;
        }

        result = 0x40000001;
    }

    side = FX_Mul(x0 - x3, y - y0) - FX_Mul(y0 - y3, x - x0);
    side = (side > 0) ? 1 : ((side < 0) ? -1 : 0);

    if (side > 0) {
        return -1;
    }

    if (side == 0) {
        result = (edgeMask & 8) ? 0x80000001 : -1;
    }

    return result;
}

// MATCHED 100%
fx32 getPolyBottom(FieldMapPoly * poly) {
    return poly->vtx[0].bottom;
}

// MATCHED 100%
fx32 getPolyHeightAt(FieldMapPoly * poly, fx32 x, fx32 y, BOOL param4) {
    if (param4 && poly->field08_16) {
        return FX32_MAX;
    }

    if (poly->shape != POLY_SHAPE_0) {
        return poly->vtx[0].z;
    }

    fx32 z0;
    fx32 z1 = poly->vtx[1].z;

    z0 = poly->vtx[0].z;

    if (z0 == z1) {
        if (poly->vtx[0].x == poly->vtx[1].x) {
            if (poly->vtx[0].x == x) {
                return z0;
            }

            if (poly->vtx[2].x == x) {
                return poly->vtx[2].z;
            }

            fx32 dz = FX_Div(FX_Mul(poly->vtx[2].z - z0, x - poly->vtx[0].x), poly->vtx[2].x - poly->vtx[0].x);
            return z0 + dz;
        }

        if (poly->vtx[0].y == y) {
            return z0;
        }

        if (poly->vtx[2].y == y) {
            return poly->vtx[2].z;
        }

        fx32 dz = FX_Div(FX_Mul(poly->vtx[2].z - z0, y - poly->vtx[0].y), poly->vtx[2].y - poly->vtx[0].y);
        return z0 + dz;
    }

    if (z0 == poly->vtx[2].z) {
        if (poly->vtx[0].x == poly->vtx[2].x) {
            if (poly->vtx[0].x == x) {
                return z0;
            }

            if (poly->vtx[1].x == x) {
                return z1;
            }

            fx32 dz = FX_Div(FX_Mul(z1 - z0, x - poly->vtx[0].x), poly->vtx[1].x - poly->vtx[0].x);
            return z0 + dz;
        }

        if (poly->vtx[0].y == y) {
            return z0;
        }

        if (poly->vtx[1].y == y) {
            return z1;
        }

        fx32 dz = FX_Div(FX_Mul(z1 - z0, y - poly->vtx[0].y), poly->vtx[1].y - poly->vtx[0].y);
        return z0 + dz;
    }

    if (poly->vtx[1].x == poly->vtx[2].x) {
        if (poly->vtx[1].x == x) {
            return z1;
        }

        if (poly->vtx[0].x == x) {
            return z0;
        }

        fx32 dz = FX_Div(FX_Mul(z0 - z1, x - poly->vtx[1].x), poly->vtx[0].x - poly->vtx[1].x);
        return z1 + dz;
    }

    if (poly->vtx[1].y == y) {
        return z1;
    }

    if (poly->vtx[0].y == y) {
        return z0;
    }

    fx32 dz = FX_Div(FX_Mul(z0 - z1, y - poly->vtx[1].y), poly->vtx[0].y - poly->vtx[1].y);
    return z1 + dz;
}

// MATCHED 100%
void clFieldChrPrim::resetAnimeSpeed() {
    s16 speed = this->getDefaultAnimeSpeed();

    clFieldCellAnime * anime = this->cellAnime;
    anime->speed = anime->baseSpeed = speed;
}

// MATCHED 100%
void clFieldChr::startFlicker(u32 mode, s8 * durations, s32 count, void (clFieldChrPrim::*callbackA)(void), void (clFieldChrPrim::*callbackB)(void)) {
    this->clFieldChrPrim::startFlicker(mode, durations, count, callbackA, callbackB);
}

// MATCHED 100%
void clFieldChr::resetCollisionFlags() { this->collisionFlags = this->defaultCollisionFlags; }

// MATCHED 100%
void clFieldChr::setCollisionFlags(u8 flags, BOOL set) {
    if (set) {
        this->collisionFlags |= flags;
    } else {
        this->collisionFlags &= ~flags;
    }

    if (flags & 2) {
        this->field2a8_5 = set;
    }
}

// MATCHED 100%
void clFieldChr::setDefaultBoundsLarge() {
    this->setChrHitBox(-16, 0, 32, 16, 64);
    this->setMapHitBox(-16, 0, 32, 16, 64);

    this->boundsLeft = FX32_CONST(-16);
    this->boundsRight = this->boundsLeft + FX32_CONST(32);
    this->boundsBottom = 0;
    this->boundsTop = this->boundsBottom + FX32_CONST(-16);
    this->boundsHeight = FX32_CONST(64);
}

// MATCHED 100%
BOOL clFieldChr::isOffScreen() {
    BOOL hasShadow = FALSE;
    clFieldCellAnime * anime = this->shadowAnime;

    if (anime != NULL && anime->visible) {
        hasShadow = TRUE;
    }

    s16 shadowY = hasShadow ? (anime->ofsY >> FX32_SHIFT) : -0x8000;
    BOOL result = TRUE;
    BOOL outY = TRUE;
    BOOL outX = TRUE;

    if (this->screenX + (this->boundsLeft >> FX32_SHIFT) < 0x100) {
        if (this->screenX + (this->boundsRight >> FX32_SHIFT) >= 0) {
            outX = FALSE;
        }
    }

    if (outX == FALSE) {
        if (this->screenY + ((this->boundsTop - this->boundsHeight) >> FX32_SHIFT) < 0xc0) {
            outY = FALSE;
        }
    }

    if (outY == FALSE) {
        s16 bottomY = this->screenY;

        if (bottomY <= shadowY) {
            bottomY = shadowY;
        }

        if (bottomY + (this->boundsBottom >> FX32_SHIFT) + 2 >= 0) {
            result = FALSE;
        }
    }

    return result;
}
