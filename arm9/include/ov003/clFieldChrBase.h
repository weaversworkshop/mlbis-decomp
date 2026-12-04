#ifndef OV003_CL_FIELD_CHR_BASE_H
#define OV003_CL_FIELD_CHR_BASE_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clFieldBase.h"

class clFieldChrBase;

typedef struct {
    u8 pad_00[0xac];
    struct {
        u32 fieldac_0 : 1;  // +0xac
        u32 fieldac_1 : 1;
        u32 fieldac_2 : 1;
        u32 fieldac_3 : 1;
        u32 : 28;
    };
    u8 pad_b0[0x8];
    u32 fieldb8;
    clFieldChrBase * fieldbc;
} UnkStruct_10;

typedef struct {
    s16 x;  // +0x0
    s16 y;  // +0x2
    s16 z;  // +0x4
    u16 field06;
    struct {
        u16 field08_0 : 1;  // +0x8
        u16 field08_1 : 7;
        u16 field08_8 : 8;
    };
    u16 field0a;
    s16 field0c;
    u16 field0e;
    struct {
        u32 field10_0 : 1;  // +0x10
        u32 field10_1 : 1;
        u32 field10_2 : 3;
        u32 field10_5 : 1;
        u32 field10_6 : 1;
        u32 field10_7 : 1;
        u32 field10_8 : 1;
        u32 field10_9 : 1;
        u32 field10_10 : 1;
        u32 field10_11 : 1;
        u32 field10_12 : 1;
        u32 field10_13 : 1;
        u32 field10_14 : 1;
        u32 field10_15 : 1;
        u32 field10_16 : 3;
        u32 field10_19 : 1;
        u32 field10_20 : 4;
        u32 field10_24 : 2;
        u32 : 6;
    };
} FieldChrSpawn;

class clFieldChrBase {
public:
    clFieldBase * field;  // +0x4
    clFieldChrBase * field08;
    clFieldChrBase * field0c;
    UnkStruct_10 field10;
    s8 id;  // +0xd0
    u8 pad_d1[0x2];
    union {
        u8 fieldd3;
        struct {
            u8 active : 1;  // +0xd3
            u8 : 1;
            u8 fieldd3_2 : 1;
            u8 : 1;
            u8 screen : 1;
            u8 : 3;
        };
    };

    u8 getScreen() const { return this->screen; }

    clFieldChrBase(clFieldBase *, u8, FieldChrSpawn *, u32);  // C2 0x0206b0f4 C1 0x0206b1b4
    virtual ~clFieldChrBase();  // D1 0x0206b274 D0 0x0206b278 D2 0x0206b28c
    virtual void savePrevState(void);  // ov003 0x0206b290
    virtual u32 getChrType(void);  // ov003 0x0206b2d8
    virtual void cancelActions(void);  // ov003 0x0206b294
    virtual void pause(void);  // ov003 0x0206b2ac
    virtual void resume(void);  // ov003 0x0206b2bc
    virtual void saveCellAnime(void);  // ov003 0x0206b2cc
    virtual void restoreCellAnime(void);  // ov003 0x0206b2d4
};

#endif

#endif
