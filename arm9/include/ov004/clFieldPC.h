#ifndef OV004_CL_FIELD_PC_H
#define OV004_CL_FIELD_PC_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChr.h"

class clFieldPC : public clFieldChr {
public:
    u8 pad_3c0[0x30];
    struct {
        u16 field3f0_0 : 4;  // +0x3f0
        u16 : 9;
        u16 field3f0_13 : 1;
        u16 : 2;
    };
    u8 pad_3f2[0x2];
    FieldChrMove field3f4;  // +0x3f4
    fx32 field438;  // +0x438
    s16 field43c;  // +0x43c
    s16 room;  // +0x43e
    u8 pad_440[0x14];
    struct {
        u32 : 1;  // +0x454
        u32 field454_1 : 1;
        u32 : 30;
    };

    virtual void func_ov004_020ac404(void);  // 0x020ac404
    virtual void func_ov004_020ac44c(void);  // 0x020ac44c
    virtual void func_ov004_020ac53c(void);  // 0x020ac53c
    virtual void func_ov004_020acc10(void);  // 0x020acc10
    virtual clFieldChr * unk_virtual_01(u32) = 0;
    virtual void unk_virtual_02(void) = 0;
    virtual void unk_virtual_03(void) = 0;
    virtual u32 unk_virtual_04(void) = 0;
    virtual void func_ov004_020acf4c(void);  // 0x020acf4c
    virtual void func_ov004_020ad010(void);  // 0x020ad010
    virtual void unk_virtual_05(void) = 0;
    virtual void func_ov004_020adf68(void);  // 0x020adf68
    virtual u32 unk_virtual_06(void) = 0;
    virtual void func_ov004_020af3bc(void);  // 0x020af3bc

    u32 func_ov004_020b1a3c(void);  // 0x020b1a3c
};

#endif

#endif
