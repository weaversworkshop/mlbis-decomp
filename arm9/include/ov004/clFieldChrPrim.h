#ifndef OV004_CL_FIELD_CHR_PRIM_H
#define OV004_CL_FIELD_CHR_PRIM_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clGuideMapChr.h"

enum FieldChrMoveState {
    MOVE_STATE_IDLE,
    MOVE_STATE_MOVING,
    MOVE_STATE_RISING,
    MOVE_STATE_FALLING
};

enum FieldChrAnimeMode { ANIME_MODE_0, ANIME_MODE_1, ANIME_MODE_2, ANIME_MODE_3, ANIME_MODE_4, ANIME_MODE_5 };

enum FieldChrAction { ACTION_NONE, ACTION_1, ACTION_2, ACTION_3, ACTION_4, ACTION_5, ACTION_6 };

enum FieldChrFlicker { FLICKER_OFF, FLICKER_1, FLICKER_2, FLICKER_3 };

enum FieldChrOrbitPlane { ORBIT_PLANE_0, ORBIT_PLANE_1, ORBIT_PLANE_2 };

typedef struct {
    union {
        struct {
            u32 axes : 3;  // +0x0
        };
        struct {
            u32 axisX : 1;  // +0x0
            u32 axisY : 1;
            u32 axisZ : 1;
            u32 paused : 1;
            u32 timed : 1;
            u32 stopAtTarget : 1;
            u32 braking : 1;
            u32 useVelocity : 1;
            u32 stopOnChrContact : 6;
            u32 stopOnMapContact : 6;
            u32 : 12;
        };
    };
    u16 angle;  // +0x4
    u16 pitch;  // +0x6
    s32 frame;  // +0x8
    fx32 stepX;  // +0xc
    fx32 stepY;  // +0x10
    fx32 stepZ;  // +0x14
    fx32 startX;  // +0x18
    fx32 startY;  // +0x1c
    fx32 startZ;  // +0x20
    fx32 targetX;  // +0x24
    fx32 targetY;  // +0x28
    fx32 targetZ;  // +0x2c
    clGuideMapChr * targetChr;  // +0x30
    union {
        s32 speed;  // +0x34
        s32 frames;  // +0x34
    };
    s32 accel;  // +0x38
    s32 maxSpeed;  // +0x3c
    s32 decel;  // +0x40
} FieldChrMove;

typedef struct {
    struct {
        u8 active : 1;  // +0x0
        u8 paused : 1;
        u8 timed : 1;
        u8 stopAtTarget : 1;
        u8 braking : 1;
        u8 useVelocity : 1;
        u8 plane : 2;
    };
    s8 dir;  // +0x1
    struct {
        u16 stopOnChrContact : 6;  // +0x2
        u16 stopOnMapContact : 6;
        u16 : 4;
    };
    s32 frame;  // +0x4
    s32 startAngle;  // +0x8
    s32 endAngle;  // +0xc
    s32 angle;  // +0x10
    s32 remaining;  // +0x14
    fx32 squash;  // +0x18
    fx32 radiusX;  // +0x1c
    fx32 radiusY;  // +0x20
    fx32 circumference;  // +0x24
    fx32 centerX;  // +0x28
    fx32 centerY;  // +0x2c
    fx32 centerZ;  // +0x30
    clGuideMapChr * centerChr;  // +0x34
    s32 speed;  // +0x38
    union {
        s32 accel;  // +0x3c
        s32 frames;  // +0x3c
    };
    s32 maxSpeed;  // +0x40
    s32 decel;  // +0x44
} FieldChrOrbit;

typedef struct {
    union {
        struct {
            u16 active : 3;  // +0x0
        };
        struct {
            u16 scaleAxes : 2;  // +0x0
        };
        struct {
            u16 scaleX : 1;  // +0x0
            u16 scaleY : 1;
            u16 rotate : 1;
            u16 scalePaused : 1;
            u16 rotatePaused : 1;
            u16 scaleTimed : 1;
            u16 rotateTimed : 1;
            u16 rotateStopAtTarget : 1;
        };
    };
    u16 scaleFramesX;  // +0x2
    u16 scaleFramesY;  // +0x4
    u16 rotateFrames;  // +0x6
    s16 scaleStepX;  // +0x8
    s16 scaleStepY;  // +0xa
    s32 rotateStep;  // +0xc
    s32 rotateRemaining;  // +0x10
    s16 startScaleX;  // +0x14
    s16 startScaleY;  // +0x16
    s32 startRot;  // +0x18
    s16 targetScaleX;  // +0x1c
    s16 targetScaleY;  // +0x1e
    s32 targetRot;  // +0x20
    s32 scaleFrame;  // +0x24
    s32 rotateFrame;  // +0x28
} FieldChrTween;

class clFieldChrPrim : public clGuideMapChr {
public:
    u16 field110;
    s16 field112;
    s16 field114;
    s16 field116;
    u16 field118;
    s16 field11a;
    fx32 velX;  // +0x11c
    fx32 velY;  // +0x120
    fx32 boundsLeft;  // +0x124
    fx32 boundsRight;  // +0x128
    fx32 boundsTop;  // +0x12c
    fx32 boundsBottom;  // +0x130
    fx32 boundsHeight;  // +0x134
    s16 screenX;  // +0x138
    u16 prevScreenX;  // +0x13a
    s16 screenY;  // +0x13c
    u16 prevScreenY;  // +0x13e
    s16 drawOfsX;  // +0x140
    u16 prevDrawOfsX;  // +0x142
    s16 drawOfsY;  // +0x144
    u16 prevDrawOfsY;  // +0x146
    u32 field148;
    u16 angle;  // +0x14c
    struct {
        u16 facing : 3;  // +0x14e
        u16 prevFacing : 3;
        u16 animeMode : 3;
        u16 : 3;
        u16 field14e_12 : 1;
        u16 : 1;
        u16 visible : 1;
        u16 skipUpdate : 1;
    };
    fx32 moveSpeed;  // +0x150
    fx32 defaultMoveSpeed;  // +0x154
    fx32 moveAccel;  // +0x158
    fx32 defaultMoveAccel;  // +0x15c
    fx32 moveMaxSpeed;  // +0x160
    fx32 defaultMoveMaxSpeed;  // +0x164
    fx32 moveDecel;  // +0x168
    fx32 defaultMoveDecel;  // +0x16c
    FieldChrMove move;  // +0x170
    FieldChrOrbit orbit;  // +0x1b4
    FieldChrTween tween;  // +0x1fc
    u16 moveState;  // +0x228
    u16 prevMoveState;  // +0x22a
    u16 field22c;
    u16 field22e;
    union {
        clFieldCellAnime * windowAnime;  // +0x230
        void (clFieldChrPrim::*flickerCallbackA)(void);  // +0x230
    };
    void (clFieldChrPrim::*flickerCallbackB)(void);  // +0x238
    const s8 * flickerCursor;  // +0x240
    union {
        u32 field244;
        struct {
            s8 flickerTimer;  // +0x244
            struct {
                u8 flickerMode : 2;  // +0x245
                u8 flickerPhase : 1;
                u8 flickerPaused : 1;
                u8 field245_4 : 4;
            };
            union {
                struct {
                    u16 field246_0b : 2;  // +0x246
                    u16 : 14;
                };
                struct {
                    u16 field246_0 : 1;  // +0x246
                    u16 offScreen : 1;
                    u16 prevOffScreen : 1;
                    u16 : 1;
                    u16 field246_4 : 1;
                    u16 hasWindowAnime : 1;
                    u16 : 1;
                    u16 field246_7 : 2;
                    u16 : 5;
                };
            };
        };
    };

    clFieldChrPrim(clFieldBase *, u8, FieldChrSpawn *, u32);  // C2 0x020976e0 C1 0x020978d0
    virtual ~clFieldChrPrim();  // D1 0x02097ac0 D0 0x02097ad4 D2 0x02097af0
    virtual void savePrevState(void);  // ov004 0x0209878c
    virtual u32 getChrType(void) { return 9; };  // ov004 0x02087a54
    virtual void cancelActions(void);  // ov004 0x0209b794
    virtual void pause(void);  // ov004 0x0209b7dc
    virtual void resume(void);  // ov004 0x0209b830
    virtual void saveCellAnime(void);  // ov004 0x0209b1b8
    virtual void restoreCellAnime(void);  // ov004 0x0209b2e4
    virtual void createCellAnime(void);  // ov004 0x02097b04
    virtual void initCellAnime(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // ov004 0x02097b98
    virtual void unloadCellAnime(void);  // ov004 0x02097e8c
    virtual void updateXform(void);  // ov004 0x02098480
    virtual void recreateCellAnime(void);  // ov004 0x02097b8c
    virtual void resetAnimeSpeed(void);  // ov004 0x020a97d8
    virtual void setAnimeSpeed(s16);  // ov004 0x02097e6c
    virtual void selectAnime(void);  // ov004 0x0209813c
    virtual BOOL isOffScreen(void);  // ov004 0x02098014
    virtual void updateCulling(void);  // ov004 0x02097f18
    virtual BOOL isTouched(void);  // ov004 0x02098098
    virtual void playAction(u32, BOOL);  // ov004 0x020982c0
    virtual void calcScreenPos(void);  // ov004 0x0209843c
    virtual void update(void);  // ov004 0x0209857c
    virtual void postUpdate(void);  // ov004 0x02098654
    virtual void updateBounds(void);  // ov004 0x02098668
    virtual void setDefaultBounds(void);  // ov004 0x0208fee4
    virtual void setDefaultBoundsLarge(void);  // ov004 0x0208feb4
    virtual void setBasePriority(u8, u8, u8, s8);  // ov004 0x02098728
    virtual void updateMoveState(void);  // ov004 0x02098754
    virtual s16 getDefaultAnimeSpeed(void);  // ov004 0x02097b84
    virtual void endMove(BOOL, FieldChrMove *);  // ov004 0x02098f6c
    virtual void stepMove(FieldChrMove *);  // ov004 0x02098fd0
    virtual void checkMoveEnd(FieldChrMove *);  // ov004 0x0209923c
    virtual void endOrbit(BOOL, FieldChrOrbit *);  // ov004 0x02099d44
    virtual void stepOrbit(FieldChrOrbit *);  // ov004 0x02099d80
    virtual void checkOrbitEnd(FieldChrOrbit *);  // ov004 0x02099edc
    virtual void moveByPad(BOOL);  // ov004 0x0209a2f0
    virtual void startFlicker(u32, s8 *, s32, void (clFieldChrPrim::*)(void), void (clFieldChrPrim::*)(void));  // ov004 0x0209aed8
    virtual void updateFlicker(void);  // ov004 0x0209afd4
    virtual void showCellAnime(void);  // ov004 0x0209b188
    virtual void hideCellAnime(void);  // ov004 0x0209b1a8
    virtual void setVisible(u32);  // ov004 0x0209b140
    virtual void createWindowAnime(void);  // ov004 0x0209b5b8
    virtual void releaseWindowAnime(void);  // ov004 0x0209b768

    void changeCellAnime(UnkStruct_FF8 *, UnkStruct_FFC *, s32, BOOL, s16);  // 0x02097ce0
    void playAnime(s32, s32, u32, BOOL);  // 0x02097ec0
    BOOL canDraw(void);  // 0x02098524
    void setFacing(u32, BOOL);  // 0x02098804
    clFieldChrPrim * findOverlappingChr(void);  // 0x02098864
    void setAnimeMode(u32);  // 0x02098994
    void setPos(fx32, fx32);  // 0x02098a34
    void resetMoveParams(void);  // 0x02098a48
    void setMoveParams(fx32, fx32, fx32, fx32);  // 0x02098a74
    void addVelocity(fx32, fx32);  // 0x02098ab4
    BOOL startMove(u32, fx32, fx32, fx32, fx32, fx32, fx32, u32, u32, FieldChrMove *);  // 0x02098b58
    BOOL startMoveToChr(clGuideMapChr *, fx32, fx32, fx32, u32, u32, FieldChrMove *);  // 0x02098ce8
    BOOL startMoveTimed(u32, s32, s32, s32, u32, u32, FieldChrMove *);  // 0x02098e0c
    BOOL startMoveToChrTimed(clGuideMapChr *, fx32, fx32, s32, u32, u32, FieldChrMove *);  // 0x02098eec
    BOOL startOrbit(u32, fx32, fx32, u32, s32, fx32, fx32, fx32, fx32, s32, fx32, u32, u32, FieldChrOrbit *);  // 0x020994ec
    BOOL startOrbitChr(clGuideMapChr *, fx32, fx32, u32, s32, s32, s32, fx32, u32, u32, FieldChrOrbit *);  // 0x0209973c
    BOOL startOrbitTimed(u32, fx32, fx32, u32, s32, s32, s32, fx32, u32, u32, FieldChrOrbit *);  // 0x02099930
    BOOL startOrbitChrTimed(clGuideMapChr *, fx32, fx32, u32, s32, s32, s32, fx32, u32, u32, FieldChrOrbit *);  // 0x02099b3c
    BOOL readPadDir(BOOL, fx32 *, fx32 *);  // 0x0209a0e0
    void calcOrbitPos(fx32 *, fx32 *, FieldChrOrbit *);  // 0x02099ff0
    BOOL startScale(u32, s16, s16, s32, s32, FieldChrTween *);  // 0x0209a344
    BOOL startScaleTimed(u32, s16, s16, s32, s32, FieldChrTween *);  // 0x0209a4f4
    void endScale(BOOL, FieldChrTween *);  // 0x0209a600
    BOOL startRotate(u32, s32, s32, s32, u32, FieldChrTween *);  // 0x0209a6b4
    BOOL startRotateTimed(u32, s32, s32, s32, u32, FieldChrTween *);  // 0x0209a7c8
    void endRotate(BOOL, FieldChrTween *);  // 0x0209a8c0
    void stepTween(FieldChrTween *);  // 0x0209a968
    void checkTweenEnd(FieldChrTween *);  // 0x0209aa54
};

#endif

#endif
