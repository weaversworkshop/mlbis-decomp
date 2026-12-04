#ifndef OV004_CL_FIELD_CHR_H
#define OV004_CL_FIELD_CHR_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChrPrim.h"
#include "ov004/fieldMapTypes.h"

enum FieldMapContact {
    MAP_CONTACT_TOP = 0x01,
    MAP_CONTACT_RIGHT = 0x02,
    MAP_CONTACT_BOTTOM = 0x04,
    MAP_CONTACT_LEFT = 0x08,
    MAP_CONTACT_CEILING = 0x10,
    MAP_CONTACT_LANDED = 0x20
};

typedef struct {
    u32 animeSpeed;  // +0x0
    fx32 speed;  // +0x4
    s32 distance;  // +0x8
    u32 wait;  // +0xc
    u32 dirSet;  // +0x10
} FieldChrWanderParam;

typedef struct {
    struct {
        u16 used : 1;  // +0x0
        u16 dirSet : 3;
        u16 wait : 11;
        u16 : 1;
    };
    u16 animeSpeed;  // +0x2
    fx32 speed;  // +0x4
    fx32 distance;  // +0x8
} FieldChrWanderPattern;

class clFieldChr : public clFieldChrPrim {
public:
    fx32 posZ;  // +0x248
    fx32 prevZ;  // +0x24c
    fx32 altitude;  // +0x250
    fx32 prevAltitude;  // +0x254
    fx32 velZ;  // +0x258
    fx32 jumpStartZ;  // +0x25c
    fx32 jumpVel;  // +0x260
    fx32 jumpGravity;  // +0x264
    fx32 jumpTerminalVel;  // +0x268
    s16 fallFrames;  // +0x26c
    s16 fallAnimeFrames;  // +0x26e
    fx32 defaultJumpVel;  // +0x270
    fx32 defaultJumpGravity;  // +0x274
    fx32 defaultJumpTerminalVel;  // +0x278
    fx32 field27c;
    fx32 field280;
    fx32 field284;
    fx32 field288;
    fx32 chrBoxLeft;  // +0x28c
    fx32 chrBoxRight;  // +0x290
    s32 chrBoxTop;  // +0x294
    s32 chrBoxBottom;  // +0x298
    s32 chrBoxHeight;  // +0x29c
    s32 chrBoxMidY;  // +0x2a0
    u32 chrTypeMask;  // +0x2a4
    union {
        u32 field2a8;
        struct {
            u32 field2a8_0 : 1;  // +0x2a8
            u32 field2a8_1 : 1;
            u32 field2a8_2 : 1;
            u32 field2a8_3 : 1;
            u32 field2a8_4 : 1;
            u32 field2a8_5 : 1;
            u32 field2a8_6 : 1;
            u32 field2a8_7 : 1;
            u32 : 9;
            u32 mapPriority0 : 1;
            u32 mapPriority1 : 1;
            u32 mapPriority2 : 1;
            u32 mapPriority3 : 1;
            u32 field2a8_21 : 1;
            u32 : 2;
            u32 field2a8_24 : 1;
            u32 field2a8_25 : 1;
            u32 field2a8_26 : 1;
            u32 field2a8_27 : 1;
            u32 field2a8_28 : 1;
            u32 : 3;
        };
        struct {
            u8 collisionFlags;  // +0x2a8
            u8 defaultCollisionFlags;  // +0x2a9
            struct {
                u8 field2aa_0 : 5;  // +0x2aa
                u8 : 3;
            };
            u8 pad_2ab[0x1];
        };
    };
    u32 field2ac;
    union {
        u32 field2b0;
        struct {
            u32 chrContact : 6;  // +0x2b0
            u32 field2b0_6 : 6;
            u32 field2b0_12 : 6;
            u32 field2b0_18 : 6;
            u32 field2b0_24 : 6;
            u32 field2b0_30 : 2;
        };
        struct {
            u32 field2b0_0b : 12;  // +0x2b0
        };
        struct {
            u32 : 4;  // +0x2b0
            u32 field2b0_4 : 1;
            u32 : 27;
        };
    };
    union {
        u16 field2b4;
        struct {
            u16 prevChrContact : 6;  // +0x2b4
            u16 field2b4_6 : 6;
            u16 field2b4_12 : 1;
            u16 field2b4_13 : 1;
            u16 field2b4_14 : 1;
            u16 field2b4_15 : 1;
        };
    };
    s8 carrierId;  // +0x2b6
    s8 prevCarrierId;  // +0x2b7
    fx32 mapBoxLeft;  // +0x2b8
    fx32 mapBoxRight;  // +0x2bc
    fx32 mapBoxTop;  // +0x2c0
    fx32 mapBoxBottom;  // +0x2c4
    fx32 mapBoxHeight;  // +0x2c8
    FieldMapPoly * firstPoly;  // +0x2cc
    fx32 polyEndX;  // +0x2d0
    fx32 wallHitX;  // +0x2d4
    fx32 wallHitY;  // +0x2d8
    fx32 groundX;  // +0x2dc
    fx32 groundY;  // +0x2e0
    union {
        u32 polyMask;  // +0x2e4
        struct {
            u32 field2e4_0 : 1;  // +0x2e4
            u32 : 31;
        };
    };
    fx32 sweepLeft;  // +0x2e8
    fx32 sweepTop;  // +0x2ec
    fx32 sweepRight;  // +0x2f0
    fx32 sweepBottom;  // +0x2f4
    union {
        u32 field2f8;
        struct {
            u32 field2f8_0 : 3;  // +0x2f8
            u32 field2f8_3 : 1;
            u32 forceWalls : 1;
            u32 forceGround : 1;
            u32 needPushOut : 1;
            u32 field2f8_7 : 1;
            u32 : 1;
            u32 mapContact : 6;
            u32 prevMapContact : 6;
            u32 field2f8_21 : 1;
            u32 field2f8_22 : 1;
            u32 wallAttrs : 5;
            u32 : 4;
        };
        struct {
            u32 collideWallsOn : 1;  // +0x2f8
            u32 collideGroundOn : 1;
            u32 resolveOn : 1;
            u32 : 10;
            u32 field2f8_13 : 1;
            u32 field2f8_14 : 1;
            u32 : 1;
            u32 field2f8_16 : 1;
            u32 : 1;
            u32 field2f8_18 : 1;
            u32 : 13;
        };
    };
    FieldMapPoly * groundPoly;  // +0x2fc
    FieldMapPoly * prevGroundPoly;  // +0x300
    clFieldCellAnime * shadowAnime;  // +0x304
    fx32 shadowDist;  // +0x308
    fx32 prevShadowDist;  // +0x30c
    union {
        struct {
            u32 jumpPaused : 1;  // +0x310
            u32 airborne : 1;
            u32 prevAirborne : 1;
            u32 fell : 1;
            u32 field310_4 : 1;
            u32 field310_5 : 3;
            u32 field310_8 : 1;
            u32 field310_9 : 1;
            u32 field310_10 : 1;
            u32 : 15;
            u32 hasShadow : 1;
            u32 shadowSize : 4;
            u32 field310_31 : 1;
        };
        struct {
            u16 field310;
            u8 field312;
            u8 pad_313[0x1];
        };
    };
    union {
        u32 field314;
        struct {
            s16 field314b;
            struct {
                u16 hopShakeState : 2;  // +0x316
                u16 hopShakeTimer : 14;
            };
        };
    };
    u32 autoMoveWait;  // +0x318
    union {
        u16 field31c;
        struct {
            u16 autoMovePatrol : 1;  // +0x31c
            u16 autoMoveOn : 1;
            u16 autoMoveMoving : 1;
            u16 autoMovePaused : 1;
            u16 : 12;
        };
    };
    u8 pad_31e[0x2];
    union {
        struct {
            struct {
                u32 wanderClamp : 1;  // +0x320
                u32 wanderAreaSet : 1;
                u32 wanderCount : 4;
                u32 wanderIndex : 2;
                u32 : 24;
            };
            s32 wanderLeft;  // +0x324
            s32 wanderTop;  // +0x328
            s32 wanderRight;  // +0x32c
            s32 wanderBottom;  // +0x330
            FieldChrWanderPattern wanderPatterns[4];  // +0x334
        };
        struct {
            struct {
                u32 patrolIndex : 4;  // +0x320
                u32 patrolCount : 5;
                u32 patrolReverse : 1;
                u32 patrolSet : 1;
                u32 patrolPingPong : 1;
                u32 patrolRandom : 1;
                u32 : 19;
            };
            s32 patrolWait;  // +0x324
            fx32 patrolPoints[32];  // +0x328
        };
    };
    clFieldChr * field3a8;
    clFieldChr * field3ac;
    clFieldChr * chrBelow;  // +0x3b0
    clFieldChr * prevChrBelow;  // +0x3b4
    clFieldChr * field3b8;
    clFieldChr * field3bc;

    clFieldChr(clFieldBase *, u8, FieldChrSpawn *, u32);  // C2 0x0209b884 C1 0x0209bc1c
    virtual ~clFieldChr();  // D1 0x0209bfb4 D0 0x0209bfc8 D2 0x0209bfe4
    virtual void savePrevState(void);  // ov004 0x020a0bfc
    virtual u32 getChrType(void) { return 3; };  // ov004 0x0208c52c
    virtual void cancelActions(void);  // ov004 0x020a35c4
    virtual void pause(void);  // ov004 0x020a3600
    virtual void resume(void);  // ov004 0x020a3630
    virtual void restoreCellAnime(void);  // ov004 0x020a34e0
    virtual void createCellAnime(void);  // ov004 0x0209bff8
    virtual void releaseCellAnime(void);  // ov004 0x0209c07c
    virtual void initCellAnime(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // ov004 0x0209c0ac
    virtual void unloadCellAnime(void);  // ov004 0x0209c18c
    virtual void updateXform(void);  // ov004 0x0209c824
    virtual void recreateCellAnime(void);  // ov004 0x0209c070
    virtual void selectAnime(void);  // ov004 0x0209c320
    virtual BOOL isOffScreen(void);  // ov004 0x020a9910
    virtual void playAction(u32, BOOL);  // ov004 0x0209c600
    virtual void calcScreenPos(void);  // ov004 0x0209c7b0
    virtual void update(void);  // ov004 0x0209ca54
    virtual void postUpdate(void);  // ov004 0x0209cb44
    virtual void updateBounds(void);  // ov004 0x0209cd54
    virtual void setDefaultBounds(void);  // ov004 0x0209cf38
    virtual void setDefaultBoundsLarge(void);  // ov004 0x020a987c
    virtual void setBasePriority(u8, u8, u8, s8);  // ov004 0x020a0314
    virtual void updateMoveState(void);  // ov004 0x020a0bb0
    virtual void endMove(BOOL, FieldChrMove *);  // ov004 0x020a14ec
    virtual void stepMove(FieldChrMove *);  // ov004 0x020a1588
    virtual void checkMoveEnd(FieldChrMove *);  // ov004 0x020a1918
    virtual void endOrbit(BOOL, FieldChrOrbit *);  // ov004 0x020a28d8
    virtual void stepOrbit(FieldChrOrbit *);  // ov004 0x020a293c
    virtual void checkOrbitEnd(FieldChrOrbit *);  // ov004 0x020a2ae8
    virtual void moveByPad(BOOL);  // ov004 0x020a2e98
    virtual void startFlicker(u32, s8 *, s32, void (clFieldChrPrim::*)(void), void (clFieldChrPrim::*)(void));  // ov004 0x020a9800
    virtual void showCellAnime(void);  // ov004 0x020a3334
    virtual void hideCellAnime(void);  // ov004 0x020a33a0
    virtual void setVisible(u32);  // ov004 0x02088d44
    virtual void updateCellAnimeXform(void);  // ov004 0x0209ca3c
    virtual s32 func_ov004_0209ca10(void);  // 0x0209ca10
    virtual void moveWithCarrier(void);  // ov004 0x0209cc08
    virtual void applyVelocity(void);  // ov004 0x0209ccf0
    virtual void setChrHitBox(s8, s8, u8, u16, u16);  // ov004 0x0209cfcc
    virtual void setCollisionFlags(u8, BOOL);  // ov004 0x020a9840
    virtual void resetCollisionFlags(void);  // ov004 0x020a9834
    virtual void setMapHitBox(s8, s8, u8, u16, u16);  // ov004 0x0209d068
    virtual void collideWithChrs(clFieldChr *);  // ov004 0x0209d0a4
    virtual void collideWithMap(void);  // ov004 0x0209fc4c
    virtual void collideWithMapSide(void);  // ov004 0x0209ff64
    virtual void updateMapPriority(u32);  // ov004 0x020a03c4
    virtual void fixDrawOrder(clFieldChr *);  // ov004 0x020a0918
    virtual fx32 getMoveSpeed(void);  // ov004 0x020a7948
    virtual void interruptMove(FieldChrMove *);  // ov004 0x020a1cc4
    virtual void interruptOrbit(FieldChrOrbit *);  // ov004 0x020a2c40
    virtual void updateShadowHeight(void);  // ov004 0x020a2efc
    virtual void endJump(void);  // ov004 0x020a30dc
    virtual void updateMapRange(void);  // ov004 0x020a33bc
    virtual u32 func_ov004_020a4628(clFieldChr *);  // 0x020a4628
    virtual u32 func_ov004_020a4638(clFieldChr *);  // 0x020a4638
    virtual u32 func_ov004_020a4648(clFieldChr *);  // 0x020a4648
    virtual u32 func_ov004_020a4658(clFieldChr *);  // 0x020a4658
    virtual void func_ov004_020a40c8(clFieldChr *, s32, s32, s32, s32, s32, fx32);  // 0x020a40c8
    virtual u32 func_ov004_020a41e4(clFieldChr *, u32, u32);  // 0x020a41e4
    virtual BOOL isOnPolyWithAttrs(u32, BOOL);  // ov004 0x020a41ec
    virtual void func_ov004_020a4578(clFieldChr *, u32 *, u32 *, u32 *, u32 *);  // 0x020a4578
    virtual void updateGround(fx32 [2][4], u32);  // ov004 0x0209ff50
    virtual void updateGroundSide(fx32, fx32, u32);  // ov004 0x020a0230

    void init(clFieldBase *, s8);  // 0x0209c1bc
    u32 getOverlapAxes(clFieldChr *);  // 0x020a0254
    void setPos(fx32, fx32, fx32);  // 0x020a0d44
    void addVelocity(fx32, fx32, u32);  // 0x020a0dd0
    BOOL startMove(u32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, u32, u32, u32, u32, FieldChrMove *);  // 0x020a0de8
    BOOL startMoveToChr(clFieldChr *, fx32, fx32, fx32, fx32, u32, u32, u32, u32, FieldChrMove *);  // 0x020a1084
    BOOL startMoveTimed(u32, fx32, fx32, fx32, fx32, u32, u32, u32, u32, FieldChrMove *);  // 0x020a1208
    BOOL startMoveToChrTimed(clFieldChr *, fx32, fx32, fx32, fx32, u32, u32, u32, u32, FieldChrMove *);  // 0x020a1398
    BOOL startOrbit(u32, fx32, fx32, fx32, u32, s32, fx32, fx32, fx32, fx32, u32, s32, fx32, u32, u32, u32, u32, FieldChrOrbit *);  // 0x020a1d14
    BOOL startOrbitChr(clFieldChr *, fx32, fx32, fx32, u32, s32, s32, u32, s32, fx32, u32, u32, u32, u32, FieldChrOrbit *);  // 0x020a2030
    BOOL startOrbitTimed(u32, fx32, fx32, fx32, u32, s32, s32, u32, s32, fx32, u32, u32, u32, u32, FieldChrOrbit *);  // 0x020a231c
    BOOL startOrbitChrTimed(clFieldChr *, fx32, fx32, fx32, u32, s32, s32, u32, s32, fx32, u32, u32, u32, u32, FieldChrOrbit *);  // 0x020a25ec
    void calcOrbitPos(fx32 *, fx32 *, fx32 *, FieldChrOrbit *);  // 0x020a2c94
    void startJump(fx32, fx32, fx32);  // 0x020a2f3c
    void startJumpToHeight(fx32, fx32, fx32);  // 0x020a2fa4
    void updateJump(void);  // 0x020a3024
    void startHopShake(void);  // 0x020a30f8
    void endHopShake(void);  // 0x020a3148
    void updateHopShake(void);  // 0x020a31b8
    void setWanderArea(s32, s32, s32, s32);  // 0x020a365c
    s32 addWanderPattern(FieldChrWanderParam *, s32);  // 0x020a3680
    void removeWanderPattern(s32);  // 0x020a3790
    void startWanderStep(void);  // 0x020a3850
    void setPatrolPath(s16 *, s32);  // 0x020a3b54
    void clearPatrolPath(void);  // 0x020a3c54
    void startPatrol(void);  // 0x020a3c6c
    void nextPatrolPoint(void);  // 0x020a3d44
    void stopAutoMove(void);  // 0x020a3e64
    void pauseAutoMove(void);  // 0x020a3ec0
    void resumeAutoMove(void);  // 0x020a3f04
    void updateAutoMove(void);  // 0x020a3f48
    u32 getBlockedCorners(fx32 [2][4]);  // 0x020a4398
    u32 getPolyAdjacency(FieldMapPoly *, FieldMapPoly *);  // 0x020a4668
    void resolveGround(fx32 [2][4], fx32 [2][4], u32);  // 0x020a4758
    void findGroundPoly(fx32 [2][4], fx32 *, fx32 *, fx32 *, FieldMapPoly **);  // 0x020a4d84
    BOOL boxCrossesPolyEdges(fx32 [2][4], FieldMapPoly *, fx32, s32);  // 0x020a50d0
    BOOL findEdgeCrossing(fx32 [2][4], u32, FieldMapPoly *, u32, fx32 *, fx32 *, fx32 *, s32, s32);  // 0x020a5664
    BOOL findGroundAtCorners(fx32 [2][4], FieldMapPoly *, fx32 *, fx32 *, fx32 *, u32, u32);  // 0x020a5e44
    BOOL findGroundAtVertices(fx32 [2][4], FieldMapPoly *, fx32 *, fx32 *, fx32 *, u32, u32);  // 0x020a5fc8
    void pushOutOfWalls(fx32 [2][4], s32);  // 0x020a63b4
    u32 getHighVtxMask(FieldMapPoly *, fx32, fx32);  // 0x020a6550
    void collideWalls(fx32 [2][4]);  // 0x020a65f4
    void collideWallCorners(fx32 [2][4]);  // 0x020a7950
    u32 intersectSegments(fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32 *, fx32 *);  // 0x020a7dac
    void getPolySideSpan(FieldMapPoly *, fx32 *, fx32 *, fx32 *, fx32 *, fx32 *);  // 0x020a83a4
    s16 findSideWallEdge(FieldMapPoly *, fx32, fx32 *, fx32 *, fx32 *);  // 0x020a8464
    void resolveGroundSide(fx32, fx32, s32, s32, u32);  // 0x020a8698
    void findGroundPolySide(fx32, fx32, fx32 *, FieldMapPoly **);  // 0x020a8a84
    void pushOutOfWallsSide(fx32, fx32);  // 0x020a8c68
    void collideWallsSide(void);  // 0x020a8fc0

    fx32 deltaZ() const { return this->posZ - this->prevZ; }
};

extern const s8 defaultFlickerDurations[0x1a];

#endif

#endif
