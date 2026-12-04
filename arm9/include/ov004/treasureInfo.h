#ifndef OV004_TREASURE_INFO_H
#define OV004_TREASURE_INFO_H

#include "types.h"

#ifdef __cplusplus

typedef struct {
    struct {
        u16 last : 1;  // +0x0
        u16 kind : 4;
        u16 hitNum : 5;
        u16 amountIdx : 5;
        u16 : 1;
    };
    u16 itemId;  // +0x2
    u16 flagId;  // +0x4
    s16 x;  // +0x6
    s16 y;  // +0x8
    s16 z;  // +0xa
} TreasureInfo;

#endif

#endif
