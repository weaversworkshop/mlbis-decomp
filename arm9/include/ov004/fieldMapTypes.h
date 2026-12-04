#ifndef OV004_FIELD_MAP_TYPES_H
#define OV004_FIELD_MAP_TYPES_H

#include "types.h"

#include <nitro/fx/fx.h>

enum FieldMapPolyShape { POLY_SHAPE_0, POLY_SHAPE_1, POLY_SHAPE_2, POLY_SHAPE_3 };

typedef struct {
    fx32 x;  // +0x0
    fx32 y;  // +0x4
    fx32 z;  // +0x8
    fx32 bottom;  // +0xc
} FieldMapVtx;

typedef struct {
    struct {
        u32 last : 1;  // +0x0
        u32 field00_1 : 1;
        u32 shape : 4;
        u32 wallEdges : 4;
        u32 field00_10 : 4;
        u32 field00_14 : 4;
        u32 field00_18 : 4;
        u32 vtxCount : 3;
        u32 : 7;
    };
    u8 pad_04[0x4];
    union {
        u32 mask;  // +0x8
        struct { u32 : 16; u32 field08_16 : 1; u32 : 5; u32 field08_22 : 1; u32 : 9; };
        struct { u16 : 16; u16 : 1; u16 attrs : 5; u16 : 10; };
    };
    FieldMapVtx vtx[4];  // +0xc
    fx32 minX;  // +0x4c
    fx32 maxX;  // +0x50
    fx32 minY;  // +0x54
    fx32 maxY;  // +0x58
} FieldMapPoly;

typedef struct {
    u32 : 1;  // +0x0
    u32 priority : 2;
    s32 height : 29;
} FieldMapPrioStep;

typedef struct {
    struct {
        u32 last : 1;  // +0x0
        u32 : 10;
        u32 field00_11 : 1;
        u32 priority : 2;
        u32 : 18;
    };
    fx32 minX;  // +0x4
    fx32 maxX;  // +0x8
    fx32 minY;  // +0xc
    fx32 maxY;  // +0x10
    fx32 baseZ;  // +0x14
    FieldMapPrioStep steps[4];  // +0x18
} FieldMapPrioZone;

#endif
