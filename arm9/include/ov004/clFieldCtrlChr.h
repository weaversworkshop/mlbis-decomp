#ifndef OV004_CL_FIELD_CTRL_CHR_H
#define OV004_CL_FIELD_CTRL_CHR_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChr.h"

class clFieldCtrlChr {
public:
    clFieldChr * field04;
    u8 pad_08[0x30];
    clFieldChr * field38;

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
    virtual void unk_virtual7(void) = 0;
    virtual void unk_virtual8(void) = 0;
    virtual void unk_virtual9(void) = 0;
    virtual clFieldChr * func_ov004_020876f8(void);  // 0x020876f8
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
};

#endif

#endif
