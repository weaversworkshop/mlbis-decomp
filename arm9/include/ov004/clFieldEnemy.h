#ifndef OV004_CL_FIELD_ENEMY_H
#define OV004_CL_FIELD_ENEMY_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChr.h"

class clFieldEnemy : public clFieldChr {
public:
    u16 defeatFlagId;  // +0x3c0
    u8 pad_3c2[0x2];
    union {
        u32 field3c4;
        struct {
            struct {
                u16 state : 3;  // +0x3c4
                u16 step : 3;
                u16 field3c4_6 : 1;
                u16 : 2;
                u16 field3c4_9 : 1;
                u16 : 3;
            };
            u16 stunTimer;  // +0x3c6
        };
    };
    

    clFieldEnemy(clFieldBase *, u8, FieldChrSpawn *, u32);  // ov004 C1 0x020a99d0
    virtual ~clFieldEnemy();  // D1 0x020a9a68 D0 0x020a9a7c
    virtual u32 getChrType(void) { return 5; };  // 0x0208d0c4
    virtual void update(void);  // 0x020a9a98
    virtual void postUpdate(void);  // 0x020a9ad4
    virtual void updateFlicker(void);  // 0x020aada4

    void stun(void);  // 0x020aa120
    void recover(void);  // 0x020aa1a0
    void remove(BOOL);  // 0x020aa1c4
    void func_ov004_020aa27c(void);  // 0x020aa27c
    void func_ov004_020aa330(void);  // 0x020aa330
    void knockOut(clFieldChr *);  // 0x020aa374
    void defeat(void);  // 0x020aa6b0
    u32 getCoinNum(void);  // 0x020aa7a4

    inline void flicker(s8 * durations, s32 count) {
        this->startFlicker(2, durations, count, &clFieldChrPrim::showCellAnime, &clFieldChrPrim::hideCellAnime);
    }
};

#endif

#endif
