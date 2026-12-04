#ifndef OV003_FIELD_ROOM_INFO_H
#define OV003_FIELD_ROOM_INFO_H

#include "types.h"

typedef struct {
    struct {
        u32 field0_0 : 2;
        u32 field0_2 : 10;
        u32 field0_12 : 6;
        u32 : 4;
        u32 field0_22 : 10;
    };
    struct {
        u32 field4_0 : 5;
        u32 field4_5 : 15;
        u32 field4_20 : 12;
    };
    struct {
        u32 field8_0 : 12;
        u32 bgm : 20;
    };
} FieldRoomInfo;

#ifdef __cplusplus
extern "C" {
#endif

extern const u32 data_ov003_020735e8[6];
extern const FieldRoomInfo data_ov003_02073600[681];

#ifdef __cplusplus
}
#endif

#endif
