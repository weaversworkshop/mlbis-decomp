#ifndef OV004_CL_FIELD_BOARD_H
#define OV004_CL_FIELD_BOARD_H

#include "types.h"

#ifdef __cplusplus

#include "ov004/clFieldChr.h"

class clFieldBoard : public clFieldChr {
public:
    union {
        u32 field3c0;
        struct {
            u16 kind : 3;
            u16 moving : 3;
            u16 : 10;
        };
    };

    clFieldBoard(clFieldBase *, u8, FieldChrSpawn *, u32);  // ov004 C1 0x020ab5b8
    virtual ~clFieldBoard();  // D1 0x020ab5f0 D0 0x020ab604
    virtual u32 getChrType(void) { return 4; };  // ov004 0x020ac3f4
    virtual void update(void);  // ov004 0x020ab620
    virtual void postUpdate(void);  // ov004 0x020ab6b0
    virtual void collideWithChrs(clFieldChr *);  // ov004 0x020ab954
    virtual void collideWithMapSide(void);  // ov004 0x020abb5c

    void stopAt(clFieldChr *, fx32);  // 0x020abbc8
};

#endif

#endif
