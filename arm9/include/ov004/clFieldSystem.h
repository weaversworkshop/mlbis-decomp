#ifndef OV004_CL_FIELD_SYSTEM_H
#define OV004_CL_FIELD_SYSTEM_H

#include "types.h"

#ifdef __cplusplus

#include "main/clVCountTask.h"

#include "ov003/clFieldBaseSystem.h"
#include "ov003/clGuideMapChr.h"
#include "ov004/clFieldCtrlChr.h"

typedef struct {
    clFieldCtrlChr * field00[2];
    u8 pad_08[0x8];
    struct {
        u16 field10_0 : 1;
        u16 field10_1 : 1;
        u16 : 14;
    };
} UnkStruct_F6C;

class clFieldSystem : public clFieldBaseSystem {
public:
    UnkStruct_F6C * field6c;
    u32 field70;
    u8 pad_74[0x4];
    clVCountTask * field78;
    clVCountTask * field7c;
    u32 field80;
    u8 pad_84[0xa0];
    UnkStruct_FF8 field124[6];
    u8 pad_244[0x480];
    UnkStruct_FF8 field6c4[50];
    u8 pad_1024[0xc];
    UnkStruct_FFC field1030[7];
    u8 pad_10bc[0x4];
    u16 field10c0;
    u8 field10c2;
    u8 field10c3;
    u32 field10c4;

    clFieldSystem();  // C1 0x020cad58
    virtual ~clFieldSystem();  // D1 0x020cadc4 D0 0x020cae94
    virtual void func_ov005_02110610(void);  // ov005 0x02110610

    UnkStruct_FF8 * func_ov004_020cc21c(u16);  // 0x020cc21c
    BOOL func_ov004_020cc260(u16, u8, s32 *, s32 *);  // 0x020cc260
};

extern clFieldSystem * data_ov004_0210fda8;

#endif

#endif
