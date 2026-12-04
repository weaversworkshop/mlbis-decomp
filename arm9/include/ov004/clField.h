#ifndef OV004_CL_FIELD_H
#define OV004_CL_FIELD_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clFieldBase.h"
#include "ov003/clFieldCellAnime.h"
#include "ov003/clFieldChrBase.h"
#include "ov004/clFDfx.h"
#include "ov004/clFieldPC.h"
#include "ov004/fieldMapTypes.h"

typedef struct {
    union {
        struct {
            u16 field00_0 : 1;  // +0x0
            u16 fade : 1;
            u16 field00_2 : 1;
            u16 facing : 3;
            u16 field00_6 : 3;
            u16 walkIn : 1;
            u16 field00_10 : 3;
            u16 : 3;
        };
        struct {
            u16 : 10;  // +0x0
            u16 field00_10b : 1;
            u16 field00_11b : 1;
            u16 field00_12b : 1;
            u16 field00_13b : 1;
            u16 : 2;
        };
    };
    u8 pad_02;
    s8 bgm;  // +0x3
    u16 room;  // +0x4
    s16 field06;
    s16 x;  // +0x8
    s16 y;  // +0xa
    s16 z;  // +0xc
    s16 field0e;
    s16 field10;
    s16 field12;
} ChangeRoomState;

typedef struct {
    u8 pad_00[0x1c];
} UnkStruct_152c;

class clField : public clFieldBase {
public:
    u8 pad_d4[0x4];
    clFieldChrBase * fieldd8;
    u8 pad_dc[0xd44];
    u32 fielde20[0xa8];
    u32 field10c0[0x80];
    u8 pad_12c0[0x120];
    FieldMapPoly * mapPolys;  // +0x13e0
    FieldMapPrioZone * prioZones;  // +0x13e4
    u8 pad_13e8[0x54];
    clFieldCellAnime * field143c[16];
    u8 pad_147c[0x4];
    ChangeRoomState field1480;
    u8 pad_1494[0x98];
    UnkStruct_152c field152c;
    u8 pad_1548[0x49];
    struct {
        u8 : 5;  // +0x1591
        u8 field1591_5 : 1;
        u8 : 2;
    };
    u8 pad_1592[0x2];
    s8 field1594;
    u8 pad_1595;
    s8 field1596;
    u8 pad_1597[0x69];
    struct {
        u32 field1600_0 : 4;  // +0x1600
        u32 : 28;
    };

    virtual void init(void);  // ov005 0x02112338
    virtual void unk_virtual_01(void);  // 0x02095694
    virtual void func_ov003_0206a9f8(void);  // 0x020875d4
    virtual void unk_virtual_02(void);  // 0x02087814
    virtual void createObjMans(void);  // 0x02087a5c
    virtual void destroyObjMans(void);  // 0x02087adc
    virtual void unk_virtual_03(void);  // 0x0208a744
    virtual u32 unk_virtual_05(void);  // 0x0208d3d8
    virtual nsObjSys::clVramManBase * unk_virtual_06(void);  // 0x0208d3e0
    virtual nsObjSys::clVramManBase * unk_virtual_07(void);  // 0x0208d3e8
    virtual s32 unk_virtual_14(void) = 0;
    virtual void func_ov004_0208b42c(void);  // 0x0208b42c
    virtual void func_ov004_02088e4c(void);  // 0x02088e4c
    virtual void func_ov004_020926bc(void);  // 0x020926bc
    virtual void func_ov004_020875b0(void);  // 0x020875b0
    virtual void unk_virtual_15(void) = 0;
    virtual void func_ov004_0208db9c(void);  // 0x0208db9c
    virtual void func_ov004_0208aa24(void);  // 0x0208aa24
    virtual void func_ov004_0208ac50(void);  // 0x0208ac50
    virtual void func_ov004_0208adb4(void);  // 0x0208adb4
    virtual void unk_virtual_16(void) = 0;
    virtual void unk_virtual_17(void) = 0;
    virtual void unk_virtual_18(void) = 0;
    virtual clFDfx * unk_virtual_19(u32) = 0;
    virtual void unk_virtual_20(void) = 0;
    virtual void func_ov004_0208bd28(void);  // 0x0208bd28
    virtual void func_ov004_0208d930(void);  // 0x0208d930
    virtual void unk_virtual_21(clFieldChrBase *) = 0;
    virtual void func_ov004_0208da00(void);  // 0x0208da00
    virtual void func_ov004_0208dc98(void);  // 0x0208dc98
    virtual void func_ov004_0208e604(void);  // 0x0208e604
    virtual void func_ov004_0208e630(void);  // 0x0208e630
    virtual void unk_virtual_22(void) = 0;
    virtual void func_ov004_0208d8cc(void);  // 0x0208d8cc
    virtual void func_ov004_0208d8b0(void);  // 0x0208d8b0
    virtual void func_ov004_0208f4cc(void);  // 0x0208f4cc
    virtual void func_ov004_02091d10(void);  // 0x02091d10

    void func_ov004_02089484(clFieldChr *, fx32, fx32);  // 0x02089484
    void func_ov004_020899c8(clFieldChrBase *, fx32, fx32, s32, u32, u32, UnkStruct_152c *);  // 0x020899c8
    void func_ov004_0208b908(u8 *, s32, s32);  // 0x0208b908
    void changeRoom(s32, s16, s16, s16, s32, s32, s16, s32, s32, s32, s16, s32);  // 0x020959bc

    void func_ov004_02095fdc(void);  // 0x02095fdc
    void func_ov004_02096980(void);  // 0x02096980

    u32 func_ov004_02096bcc(clFieldPC *);  // 0x02096bcc
    void func_ov004_02096c3c(void);  // 0x02096c3c
    void func_ov004_0209767c(void);  // 0x0209767c

    clFieldCellAnime * getFreeCellAnime(void) {
        clFieldCellAnime ** r3 = &this->field143c[15];
        for (s32 r2 = 8; r2 != 0; r2--, r3--) {
            if ((*r3)->state == 0) {
                return *r3;
            }
        }
        return NULL;
    }
};

#endif

#endif
