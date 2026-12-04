#ifndef MAIN_CL_GAME_MAIN_H
#define MAIN_CL_GAME_MAIN_H

#include "types.h"

#define BITSET_GET(ptr,idx) (((ptr)[idx >> 5] >> ((idx) & 0x1f)) & 1)
#define BITSET_SET(ptr,idx) ((ptr)[(idx) >> 5] |= 1 << ((idx) & 0x1f))
#define BITSET_CLR(ptr,idx) ((ptr)[(idx) >> 5] &= ~(1 << ((idx) & 0x1f)))

#ifdef __cplusplus

#include "main/clGlobalEvent.h"
#include "main/task.h"

class clGameMain : public clTask {
public:
    u8 pad_18[0x10];
    u16 gameMode;  // +0x28
    u16 prevGameMode;  // +0x2a

    clGameMain();  // C1 0x02069cb8
    virtual ~clGameMain() {};  // D1 0x020057cc D0 0x020057e0
    virtual void run(void);  // 0x02004ce8

    void change(u16);  // 0x020057ac
};

extern clGameMain * gameMain;

extern "C" {
#endif // __cplusplus

#include "main/playerStatus.h"

#define MSG_BANK_KEYITEM  0
#define MSG_BANK_ITEM     1
#define MSG_BANK_BADGE    2
#define MSG_BANK_GEAR     3
#define MSG_BANK_COUNT    4

typedef struct {
    u32 field000[16];
    u32 field040[5];
    u32 field054[2];
    u32 field05c[34];
    u32 field0e4[128];
    u8 field2e4[152];
    u8 field37c[2][7];
    u8 pad_38a[0x2];
    PartyStatus party;  // +0x38c
    struct {
        u8 field4cc_0 : 1;  // +0x4cc
        u8 field4cc_1 : 1;
        u8 field4cc_2 : 1;
        u8 field4cc_3 : 2; // current save slot (0/1) ?? 
        u8 : 3;
    };
    u8 language;  // +0x4cd
    u8 field4ce;
    u8 pad_4cf[0x1];
    u32 field4d0;
    const u32 * field4d4;
    u32 * messageBanks[MSG_BANK_COUNT];  // +0x4d8
    u16 field4e8[10];
    u16 field4fc;
    u16 field4fe;
    u16 field500;
    u16 field502;
    union {
        struct {
            u32 field504_0 : 2;  // +0x504
            u32 field504_2 : 2;
            u32 field504_4 : 1;
            u32 field504_5 : 2;
            u32 : 6;
            u32 field504_13 : 2;
            u32 : 17;
        };
        struct {
            u32 field504_0b : 1;  // +0x504
            u32 field504_1b : 1;
        };
    };
    s16 field508[6];
} GameWork;

extern GameWork gameWork;

#ifdef __cplusplus

u32 getRegFlag(u16, clGlobalEvent *, clLocalEvent *);  // 0x020058bc
void putRegFlag(u16, s32, clGlobalEvent *, clLocalEvent *);  // 0x02005a78
u8 * getMessageText(u16, u16);  // 0x02005ca4

} // extern "C"
#endif

#endif
