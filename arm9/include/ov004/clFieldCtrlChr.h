#ifndef OV004_CL_FIELD_CTRL_CHR_H
#define OV004_CL_FIELD_CTRL_CHR_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldPC.h"

class clFieldCtrlChr {
public:
    clFieldPC * field04;
    clFieldChr * field08;
    struct {
        u32 field0c_0 : 1;  // +0xc
        u32 field0c_1 : 1;
        u32 : 7;
        u32 field0c_9 : 1;
        u32 : 1;
        u32 field0c_11 : 4;
        u32 : 17;
    };
    struct {
        u32 field10_0 : 1;  // +0x10
        u32 field10_1 : 1;
        u32 field10_2 : 1;
        u32 : 2;
        u32 field10_5 : 2;
        u32 : 2;
        u32 field10_9 : 1;
        u32 : 22;
    };
    u8 pad_14[0x22];
    u16 room;  // +0x36
    clFieldPC * field38;
    clFieldChr * field3c;
    u8 pad_40[0x958];
    fx32 field998;

    clFieldCtrlChr();  // ov005 C1 0x021108f0
    virtual ~clFieldCtrlChr();  // D1 0x020b52f4 D0 0x020b5340
    virtual void unk_virtual1(void) = 0;
    virtual void unk_virtual2(void) = 0;
    virtual void func_ov004_020b55f8(void);  // 0x020b55f8
    virtual void func_ov004_020b57e0(void);  // 0x020b57e0
    virtual void unk_virtual3(void) = 0;
    virtual void unk_virtual4(void) = 0;
    virtual void unk_virtual5(void) = 0;
    virtual void unk_virtual6(void) = 0;
    virtual void unk_virtual7(s32) = 0;
    virtual void unk_virtual8(void) = 0;
    virtual void unk_virtual9(void) = 0;
    virtual clFieldPC * func_ov004_020876f8(void);  // 0x020876f8
    virtual void func_ov004_0208ee3c(void);  // 0x0208ee3c
    virtual void func_ov004_020b6138(void);  // 0x020b6138
    virtual void unk_virtual10(void) = 0;
    virtual void unk_virtual11(void) = 0;
    virtual void unk_virtual12(void) = 0;
    virtual void func_ov004_020ca31c(void);  // 0x020ca31c
    virtual void func_ov004_020b6570(void);  // 0x020b6570
    virtual void func_ov004_020c91bc(void);  // 0x020c91bc
    virtual void func_ov004_020c91a8(void);  // 0x020c91a8
    virtual void unk_virtual13(void) = 0;

    void func_ov004_020b6a1c(void);  // 0x020b6a1c
    void func_ov004_020c1df8(u32);  // 0x020c1df8
};

class clFieldCtrlMario : public clFieldCtrlChr {
public:

    virtual clFieldChr * func_ov004_02088dd4(void);  // 0x02088dd4
    virtual clFieldChr * func_ov004_02088ddc(void);  // 0x02088ddc
};

#endif

#endif
