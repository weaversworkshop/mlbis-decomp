#ifndef OV004_CL_FIELD_ROCK_H
#define OV004_CL_FIELD_ROCK_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clFieldCellAnime.h"
#include "ov004/clFieldChr.h"

typedef struct {
    struct {
        u16 field00_0 : 1;  // +0x0
        u16 field00_1 : 4;
        u16 : 5;
        u16 field00_10 : 5;
        u16 : 1;
    };
    u16 field02;
    u16 field04;
    s16 x;  // +0x6
    s16 y;  // +0x8
    s16 z;  // +0xa
} UnkStruct_020aae54;

class ItemPopup {
public:
    clFieldSysCellAnime * anime;  // +0x0
    u8 state;  // +0x4
    u8 timer;  // +0x5
    s16 riseSpeed;  // +0x6

    BOOL start(clFieldBase *, UnkStruct_020aae54 *, fx32, fx32);  // 0x020abc58
    void update(clFieldBase *);  // 0x020abfc4
};

class clFieldRock : public clFieldChr {
public:
    UnkStruct_020aae54 * info;  // +0x3c0
    ItemPopup itemPopup;  // +0x3c4
    union {
        u32 field3cc;
        struct {
            s16 breakFx;  // +0x3cc
            struct {
                u16 kind : 3;  // +0x3ce
                u16 field3ce_3 : 1;
                u16 breakStep : 3;
                u16 : 9;
            };
        };
    };

    clFieldRock(clFieldBase *, u8, FieldChrSpawn *, u32);  // ov004 C1 0x020aae0c
    clFieldRock(clFieldBase *, u8, UnkStruct_020aae54 *);  // C1 0x020aae54
    virtual ~clFieldRock();  // D1 0x020aafbc D0 0x020aafd0
    virtual u32 getChrType(void) { return 7; };  // 0x020ac3fc
    virtual void saveCellAnime(void);  // 0x020ab4ac
    virtual void update(void);  // 0x020aafec
    virtual void postUpdate(void);  // 0x020ab1fc
    virtual void updateShadowHeight(void);  // 0x020ab4c4

    void func_ov004_020ab4f0(u32);
};

#endif

#endif
