#ifndef OV004_CL_FIELD_BLOCK_H
#define OV004_CL_FIELD_BLOCK_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChr.h"
#include "ov004/treasureInfo.h"

enum BlockPopupState {
    POPUP_NONE = 0,
    POPUP_START = 1,
    POPUP_RISE_INIT = 0x10,
    POPUP_RISE = 0x11,
    POPUP_HOLD_INIT = 0x20,
    POPUP_HOLD = 0x21,
    POPUP_VANISH_INIT = 0x30,
    POPUP_VANISH = 0x31,
    POPUP_FALL_INIT = 0x40,
    POPUP_FALL = 0x41,
};

typedef struct {
    struct {
        u32 state : 8;  // +0x0
        u32 added : 1;
        u32 : 23;
    };
    fx32 ofsY;  // +0x4
    u16 timer;  // +0x8
    u16 duration;  // +0xa
    s32 speed;  // +0xc
    s32 accel;  // +0x10
    clFieldSysCellAnime * anime;  // +0x14
} BlockPopup;

typedef struct {
    struct {
        u16 kind : 3;  // +0x0
        u16 full : 1;
        u16 bumping : 1;
        u16 emptyAfter : 1;
        u16 floating : 1;
        u16 field00_7 : 1;
        u16 : 8;
    };
    u8 floatTimer;  // +0x2
    u8 bumpTimer;  // +0x3
    struct {
        u16 timerOn : 1;  // +0x4
        u16 timer : 15;
    };
    u8 hitsLeft;  // +0x6
    u8 nextPopup;  // +0x7
    u8 amountIdx;  // +0x8
    u16 itemId;  // +0xa
    clFieldSysCellAnime * lastPopup;  // +0xc
    BlockPopup popups[6];  // +0x10
} BlockWork;

class clFieldBlockBase : public clFieldChr {
public:
    clFieldBlockBase(clFieldBase *, u8, FieldChrSpawn *, u32);  // C1 0x020cfe04
    virtual ~clFieldBlockBase();  // D1 0x020cfe34 D0 0x020cfe48 D2 0x020cfe64
    virtual u32 getChrType(void) { return 6; };  // ov004 0x02092108
    virtual void update(void) = 0;
};

class clFieldBlock : public clFieldBlockBase {
public:
    BlockWork work;  // +0x3c0

    clFieldBlock(clFieldBase *, u8, FieldChrSpawn *, u32);  // ov004 C1 0x020cfe78
    clFieldBlock(clFieldBase *, u8, TreasureInfo *);  // C1 0x020cff48
    virtual ~clFieldBlock();  // D1 0x020d0150 D0 0x020d0164
    virtual void saveCellAnime(void);  // 0x020d1044
    virtual void initCellAnime(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // 0x020d0180
    virtual void updateXform(void);  // 0x020d01cc
    virtual void update(void);  // 0x020d030c
    virtual void postUpdate(void);  // 0x020d0a60
    virtual void hit(u8, u8);  // 0x020d0a6c
    virtual void setFull(u16);  // 0x020d0e94
    virtual void setFloat(u16);  // 0x020d0f78
    virtual void freePopup(u32);  // 0x020d0fc4
};

#endif

#endif
