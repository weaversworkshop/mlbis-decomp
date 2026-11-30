#ifndef OV004_CL_FIELD_CHR_PRIM_H
#define OV004_CL_FIELD_CHR_PRIM_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clGuideMapChr.h"

typedef struct {
    union {
        struct {
            u32 field00_0 : 3;
        };
        struct {
            u32 field00_0b : 1;
            u32 field00_1 : 1;
            u32 : 1;
            u32 field00_3 : 1;
            u32 field00_4 : 1;
            u32 field00_5 : 1;
            u32 field00_6 : 1;
            u32 field00_7 : 1;
            u32 field00_8 : 6;
            u32 field00_14 : 6;
            u32 : 12;
        };
    };
    u16 field04;
    u8 pad_06[0x2];
    s32 field08;
    fx32 field0c;
    fx32 field10;
    u8 pad_14[0x4];
    fx32 field18;
    fx32 field1c;
    u8 pad_20[0x4];
    fx32 field24;
    fx32 field28;
    u8 pad_2c[0x4];
    clGuideMapChr * field30;
    s32 field34;
    s32 field38;
    s32 field3c;
    s32 field40;
} UnkStruct_F170;

typedef struct {
    struct {
        u8 field00_0 : 1;
        u8 field00_1 : 1;
        u8 field00_2 : 1;
        u8 field00_3 : 1;
        u8 field00_4 : 1;
        u8 field00_5 : 1;
        u8 : 2;
    };
    s8 field01;
    u8 pad_02[0x2];
    s32 field04;
    s32 field08;
    s32 field0c;
    s32 field10;
    s32 field14;
    fx32 field18;
    fx32 field1c;
    fx32 field20;
    fx32 field24;
    fx32 field28;
    fx32 field2c;
    u8 pad_30[0x4];
    clGuideMapChr * field34;
    s32 field38;
    s32 field3c;
    s32 field40;
    s32 field44;
} UnkStruct_F1B4;

typedef struct {
    union {
        struct {
            u16 field00_0 : 3;
        };
        struct {
            u16 field00_0b : 2;
        };
        struct {
            u16 field00_0c : 1;
            u16 field00_1 : 1;
            u16 field00_2 : 1;
            u16 field00_3 : 1;
            u16 field00_4 : 1;
            u16 field00_5 : 1;
            u16 field00_6 : 1;
            u16 field00_7 : 1;
        };
    };
    u16 field02;
    u16 field04;
    u16 field06;
    s16 field08;
    s16 field0a;
    s32 field0c;
    s32 field10;
    s16 field14;
    s16 field16;
    s32 field18;
    s16 field1c;
    s16 field1e;
    s32 field20;
    s32 field24;
    s32 field28;
} UnkStruct_F1FC;

class clFieldChrPrim : public clGuideMapChr {
public:
    u16 field110;
    s16 field112;
    s16 field114;
    s16 field116;
    u16 field118;
    s16 field11a;
    fx32 field11c;
    fx32 field120;
    fx32 field124;
    fx32 field128;
    fx32 field12c;
    fx32 field130;
    fx32 field134;
    s16 field138;
    u16 field13a;
    s16 field13c;
    u16 field13e;
    s16 field140;
    u16 field142;
    s16 field144;
    u16 field146;
    u32 field148;
    u16 field14c;
    struct {
        u16 field14e_0 : 3;
        u16 field14e_3 : 3;
        u16 field14e_6 : 3;
        u16 : 3;
        u16 field14e_12 : 1;
        u16 : 1;
        u16 field14e_14 : 1;
        u16 field14e_15 : 1;
    };
    fx32 field150;
    fx32 field154;
    fx32 field158;
    fx32 field15c;
    fx32 field160;
    fx32 field164;
    fx32 field168;
    fx32 field16c;
    UnkStruct_F170 field170;
    UnkStruct_F1B4 field1b4;
    UnkStruct_F1FC field1fc;
    u16 field228;
    u16 field22a;
    u16 field22c;
    u16 field22e;
    union {
        clFieldCellAnime * field230;
        void (clFieldChrPrim::*field230b)(void);
    };
    void (clFieldChrPrim::*field238)(void);
    s8 * field240;
    union {
        u32 field244;
        struct {
            s8 field244b;
            struct {
                u8 field245_0 : 2;
                u8 field245_2 : 1;
                u8 field245_3 : 1;
                u8 field245_4 : 4;
            };
            struct {
                u16 field246_0 : 1;
                u16 field246_1 : 1;
                u16 field246_2 : 1;
                u16 : 2;
                u16 field246_5 : 1;
                u16 : 1;
                u16 field246_7 : 2;
                u16 : 5;
            };
        };
    };

    clFieldChrPrim(clFieldBase *, u8, UnkStruct_0206b0f4 *, u32);  // C2 0x020976e0 C1 0x020978d0
    virtual ~clFieldChrPrim();  // D1 0x02097ac0 D0 0x02097ad4 D2 0x02097af0
    virtual void func_ov003_0206b290(void);  // ov004 0x0209878c
    virtual u32 func_ov003_0206b2d8(void);  // ov004 0x02087a54
    virtual void func_ov003_0206b294(void);  // ov004 0x0209b794
    virtual void func_ov003_0206b2ac(void);  // ov004 0x0209b7dc
    virtual void func_ov003_0206b2bc(void);  // ov004 0x0209b830
    virtual void func_ov003_0206b2cc(void);  // ov004 0x0209b1b8
    virtual void func_ov003_0206b2d4(void);  // ov004 0x0209b2e4
    virtual void func_ov007_02115bf4(void);  // ov004 0x02097b04
    virtual void func_ov007_02115c74(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // ov004 0x02097b98
    virtual void func_ov007_02115d54(void);  // ov004 0x02097e8c
    virtual void func_ov007_02115d88(void);  // ov004 0x02098480
    virtual void func_ov004_02097b8c(void);  // 0x02097b8c
    virtual void func_ov004_020a97d8(void);
    virtual void func_ov004_02097e6c(s16);  // 0x02097e6c
    virtual void func_ov004_0209813c(void);  // 0x0209813c
    virtual BOOL func_ov004_02098014(void);  // 0x02098014
    virtual void func_ov004_02097f18(void);  // 0x02097f18
    virtual BOOL func_ov004_02098098(void);  // 0x02098098
    virtual void func_ov004_020982c0(u32, BOOL);  // 0x020982c0
    virtual void func_ov004_0209843c(void);  // 0x0209843c
    virtual void func_ov004_0209857c(void);  // 0x0209857c
    virtual void func_ov004_02098654(void);  // 0x02098654
    virtual void func_ov004_02098668(void);  // 0x02098668
    virtual void func_ov004_0208fee4(void);
    virtual void func_ov004_0208feb4(void);
    virtual void func_ov004_02098728(u8, u8, u8, s8);  // 0x02098728
    virtual void func_ov004_02098754(void);  // 0x02098754
    virtual s16 func_ov004_02097b84(void);  // 0x02097b84
    virtual void func_ov004_02098f6c(clGuideMapChr *, UnkStruct_F170 *);  // 0x02098f6c
    virtual void func_ov004_02098fd0(UnkStruct_F170 *);  // 0x02098fd0
    virtual void func_ov004_0209923c(UnkStruct_F170 *);  // 0x0209923c
    virtual void func_ov004_02099d44(u32, UnkStruct_F1B4 *);  // 0x02099d44
    virtual void func_ov004_02099d80(UnkStruct_F1B4 *);  // 0x02099d80
    virtual void func_ov004_02099edc(UnkStruct_F1B4 *);  // 0x02099edc
    virtual void func_ov004_0209a2f0(u32);  // 0x0209a2f0
    virtual void func_ov004_0209aed8(u32, s8 *, s32, void (clFieldChrPrim::*)(void), void (clFieldChrPrim::*)(void));  // 0x0209aed8
    virtual void func_ov004_0209afd4(void);  // 0x0209afd4
    virtual void func_ov004_0209b188(void);  // 0x0209b188
    virtual void func_ov004_0209b1a8(void);  // 0x0209b1a8
    virtual void func_ov004_0209b140(u32);  // 0x0209b140
    virtual void func_ov004_0209b5b8(void);  // 0x0209b5b8
    virtual void func_ov004_0209b768(void);  // 0x0209b768

    void func_ov004_02097ce0(UnkStruct_FF8 *, UnkStruct_FFC *, s32, BOOL, s16);  // 0x02097ce0
    void func_ov004_02097ec0(s32, s32, u32, BOOL);  // 0x02097ec0
    BOOL func_ov004_02098524(void);  // 0x02098524
    void func_ov004_02098804(u32, BOOL);  // 0x02098804
    clFieldChrPrim * func_ov004_02098864(void);  // 0x02098864
    void func_ov004_02098994(u32);  // 0x02098994
    void func_ov004_02098a34(fx32, fx32);  // 0x02098a34
    void func_ov004_02098a48(void);  // 0x02098a48
    void func_ov004_02098a74(fx32, fx32, fx32, fx32);  // 0x02098a74
    void func_ov004_02098ab4(fx32, fx32);  // 0x02098ab4
    BOOL func_ov004_02098b58(u32, fx32, fx32, fx32, fx32, fx32, fx32, u32, u32, UnkStruct_F170 *);  // 0x02098b58
    BOOL func_ov004_02098ce8(clGuideMapChr *, fx32, fx32, fx32, u32, u32, UnkStruct_F170 *);  // 0x02098ce8
    BOOL func_ov004_02098e0c(u32, s32, s32, s32, u32, u32, UnkStruct_F170 *);  // 0x02098e0c
    BOOL func_ov004_02098eec(clGuideMapChr *, fx32, fx32, s32, u32, u32, UnkStruct_F170 *);  // 0x02098eec
    BOOL func_ov004_020994ec(u32, fx32, fx32, u32, s32, fx32, fx32, fx32, fx32, s32, fx32, u32, u32, UnkStruct_F1B4 *);  // 0x020994ec
    BOOL func_ov004_0209973c(clGuideMapChr *, fx32, fx32, u32, s32, s32, s32, fx32, u32, u32, UnkStruct_F1B4 *);  // 0x0209973c
    BOOL func_ov004_02099930(u32, fx32, fx32, u32, s32, s32, s32, fx32, u32, u32, UnkStruct_F1B4 *);  // 0x02099930
    BOOL func_ov004_02099b3c(clGuideMapChr *, fx32, fx32, u32, s32, s32, s32, fx32, u32, u32, UnkStruct_F1B4 *);  // 0x02099b3c
    BOOL func_ov004_0209a0e0(u32, fx32 *, fx32 *);  // 0x0209a0e0
    void func_ov004_02099ff0(fx32 *, fx32 *, UnkStruct_F1B4 *);  // 0x02099ff0
    BOOL func_ov004_0209a344(u32, s16, s16, s32, s32, UnkStruct_F1FC *);  // 0x0209a344
    BOOL func_ov004_0209a4f4(u32, s16, s16, s32, s32, UnkStruct_F1FC *);  // 0x0209a4f4
    void func_ov004_0209a600(BOOL, UnkStruct_F1FC *);  // 0x0209a600
    BOOL func_ov004_0209a6b4(u32, s32, s32, s32, u32, UnkStruct_F1FC *);  // 0x0209a6b4
    BOOL func_ov004_0209a7c8(u32, s32, s32, s32, u32, UnkStruct_F1FC *);  // 0x0209a7c8
    void func_ov004_0209a8c0(BOOL, UnkStruct_F1FC *);  // 0x0209a8c0
    void func_ov004_0209a968(UnkStruct_F1FC *);  // 0x0209a968
    void func_ov004_0209aa54(UnkStruct_F1FC *);  // 0x0209aa54
};

#endif

#endif
