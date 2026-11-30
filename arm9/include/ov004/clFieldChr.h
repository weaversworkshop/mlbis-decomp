#ifndef OV004_CL_FIELD_CHR_H
#define OV004_CL_FIELD_CHR_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChrPrim.h"

class clFieldChr : public clFieldChrPrim {
public:
    u32 field248;
    u32 field24c;
    u32 field250;
    u32 field254;
    u32 field258;
    u32 field25c;
    u32 field260;
    u32 field264;
    u32 field268;
    s16 field26c;
    s16 field26e;
    u32 field270;
    u32 field274;
    u32 field278;
    u32 field27c;
    u32 field280;
    u32 field284;
    u32 field288;
    u32 field28c;
    u32 field290;
    u32 field294;
    u32 field298;
    u32 field29c;
    u32 field2a0;
    u32 field2a4;
    u32 field2a8;
    u32 field2ac;
    u32 field2b0;
    u16 field2b4;
    s8 field2b6;
    s8 field2b7;
    u32 field2b8;
    u32 field2bc;
    u32 field2c0;
    u32 field2c4;
    u32 field2c8;
    u32 field2cc;
    u32 field2d0;
    u32 field2d4;
    u32 field2d8;
    u32 field2dc;
    u32 field2e0;
    u32 field2e4;
    u32 field2e8;
    u32 field2ec;
    u32 field2f0;
    u32 field2f4;
    u32 field2f8;
    u32 field2fc;
    u32 field300;
    u32 field304;
    u32 field308;
    u32 field30c;
    u32 field310;
    u32 field314;
    u32 field318;
    u16 field31c;
    u8 pad_31e[0x2];
    u32 field320;
    u32 field324;
    u32 field328;
    u32 field32c;
    u32 field330;
    u8 field334[0x30];
    u8 pad_364[0x44];
    u32 field3a8;
    u32 field3ac;
    u32 field3b0;
    u32 field3b4;
    u32 field3b8;
    u32 field3bc;

    clFieldChr(clFieldBase *, u8, UnkStruct_0206b0f4 *, u32);  // C2 0x0209b884 C1 0x0209bc1c
    virtual ~clFieldChr();  // D1 0x0209bfb4 D0 0x0209bfc8 D2 0x0209bfe4
    virtual void func_ov003_0206b290(void);  // 0x020a0bfc
    virtual u32 func_ov003_0206b2d8(void);  // 0x0208c52c
    virtual void func_ov003_0206b294(void);  // 0x020a35c4
    virtual void func_ov003_0206b2ac(void);  // 0x020a3600
    virtual void func_ov003_0206b2bc(void);  // 0x020a3630
    virtual void func_ov003_0206b2d4(void);  // 0x020a34e0
    virtual void func_ov007_02115bf4();  // 0x0209bff8
    virtual void releaseCellAnime(void);  // ov003 0x0209c07c
    virtual void func_ov007_02115c74(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // 0x0209c0ac
    virtual void func_ov007_02115d54();  // 0x0209c18c
    virtual void func_ov007_02115d88();  // 0x0209c824
    virtual void func_ov004_02097b8c(void);  // 0x0209c070
    virtual void func_ov004_0209813c(void);  // 0x0209c320
    virtual BOOL func_ov004_02098014(void);  // 0x020a9910
    virtual void func_ov004_020982c0(u32, BOOL);  // 0x0209c600
    virtual void func_ov004_0209843c(void);  // 0x0209c7b0
    virtual void func_ov004_0209857c(void);  // 0x0209ca54
    virtual void func_ov004_02098654(void);  // 0x0209cb44
    virtual void func_ov004_02098668(void);  // 0x0209cd54
    virtual void func_ov004_0208fee4(void);  // 0x0209cf38
    virtual void func_ov004_0208feb4(void);  // 0x020a987c
    virtual void func_ov004_02098728(void);  // 0x020a0314
    virtual void func_ov004_02098754(void);  // 0x020a0bb0
    virtual void func_ov004_02098f6c(void);  // 0x020a14ec
    virtual void func_ov004_02098fd0(void);  // 0x020a1588
    virtual void func_ov004_0209923c(void);  // 0x020a1918
    virtual void func_ov004_02099d44(void);  // 0x020a28d8
    virtual void func_ov004_02099d80(void);  // 0x020a293c
    virtual void func_ov004_02099edc(void);  // 0x020a2ae8
    virtual void func_ov004_0209a2f0(void);  // 0x020a2e98
    virtual void func_ov004_0209aed8(u32, s8 *, s32, void (clFieldChrPrim::*)(void), void (clFieldChrPrim::*)(void));  // 0x020a9800
    virtual void func_ov004_0209b188(void);  // 0x020a3334
    virtual void func_ov004_0209b1a8(void);  // 0x020a33a0
    virtual void func_ov004_0209b140(void);  // 0x02088d44
    virtual void func_ov004_0209ca3c(void);
    virtual void func_ov004_0209ca10(void);
    virtual void func_ov004_0209cc08(void);
    virtual void func_ov004_0209ccf0(void);
    virtual void func_ov004_0209cfcc(void);
    virtual void func_ov004_020a9840(void);
    virtual void func_ov004_020a9834(void);
    virtual void func_ov004_0209d068(void);
    virtual void func_ov004_0209d0a4(void);
    virtual void func_ov004_0209fc4c(void);
    virtual void func_ov004_0209ff64(void);
    virtual void func_ov004_020a03c4(void);
    virtual void func_ov004_020a0918(void);
    virtual void func_ov004_020a7948(void);
    virtual void func_ov004_020a1cc4(void);
    virtual void func_ov004_020a2c40(void);
    virtual void func_ov004_020a2efc(void);
    virtual void func_ov004_020a30dc(void);
    virtual void func_ov004_020a33bc(void);
    virtual void func_ov004_020a4628(void);
    virtual void func_ov004_020a4638(void);
    virtual void func_ov004_020a4648(void);
    virtual void func_ov004_020a4658(void);
    virtual void func_ov004_020a40c8(void);
    virtual void func_ov004_020a41e4(void);
    virtual void func_ov004_020a41ec(void);
    virtual void func_ov004_020a4578(void);
    virtual void func_ov004_0209ff50(void);
    virtual void func_ov004_020a0230(void);
};

#endif

#endif
