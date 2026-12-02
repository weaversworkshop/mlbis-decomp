#ifndef OV003_CL_GUIDE_MAP_CHR_H
#define OV003_CL_GUIDE_MAP_CHR_H

#include "types.h"

#ifdef __cplusplus

#include "ov003/clFieldCellAnime.h"
#include "ov003/clFieldChrBase.h"

typedef struct {
    s16 field00;
    s16 field02;
    u32 field04;
    u32 field08;
    s16 field0c;
    u8 field0e;
    s8 field0f;
    struct {
        u8 field10_0 : 2;  // +0x10
        u8 field10_2 : 1;
        u8 field10_3 : 1;
        u8 field10_4 : 4;
    };
    struct {
        u8 field11_0 : 1;  // +0x11
        u8 : 5;
        u8 field11_6 : 1;
        u8 field11_7 : 1;
    };
    u16 field12;
    fx32 field14;
    fx32 field18;
    u32 field1c;
    u32 field20;
} UnkStruct_FD4;

typedef struct {
    s8 x;  // +0x0
    s8 y;  // +0x1
    u8 width;  // +0x2
    u8 depth;  // +0x3
    u8 height;  // +0x4
} UnkStruct_FF8_18;

typedef struct {
    u8 chrBox;  // +0x0
    u8 mapBox;  // +0x1
    u8 bounds;  // +0x2
    u8 pad_03[0x3];
} UnkStruct_FF8_24;

typedef struct UnkStruct_FF8 {
    FieldAnimeRes * field00;
    union {
        UnkStruct_FF8 * field04;
        YanaRes * field04Res;
    };
    u32 * field08;
    u8 * field0c;
    UnkStruct_FF8_18 * chrBoxes;  // +0x10
    UnkStruct_FF8_18 * mapBoxes;  // +0x14
    UnkStruct_FF8_18 * boundsBoxes;  // +0x18
    u8 * field1c;
    u8 * field20;
    UnkStruct_FF8_24 * animBoxes;  // +0x24
    u32 field28;
    u8 animCount;  // +0x2c
    struct {
        u8 field2d_0 : 1;  // +0x2d
        u8 : 2;
        u8 field2d_3 : 1;
        u8 : 4;
    };
    u8 pad_2e[0x2];
} UnkStruct_FF8;

typedef struct UnkStruct_FFC {
    u32 * field00;
    union {
        UnkStruct_FFC * field04;
        u32 * field04Raw;
    };
    u16 * field08;
    u32 field0c;
    struct {
        u8 field10_0 : 1;  // +0x10
        u8 : 7;
    };
    u8 pad_11[0x3];
} UnkStruct_FFC;

class clGuideMapChr : public clFieldChrBase {
public:
    union {
        clFieldCellAnime * cellAnime;  // +0xd4
        UnkStruct_FD4 savedAnime;  // +0xd4
    };
    UnkStruct_FF8 * fieldf8;
    UnkStruct_FFC * fieldfc;
    fx32 posX;  // +0x100
    fx32 prevX;  // +0x104
    fx32 posY;  // +0x108
    fx32 prevY;  // +0x10c

    clGuideMapChr(clFieldBase *, u8, UnkStruct_0206b0f4 *, u32);  // C2 0x0206b838 C1 0x0206b898
    virtual ~clGuideMapChr();  // D1 0x0206b8f8 D0 0x0206b928 D2 0x0206b960
    virtual void createCellAnime();  // ov007 0x02115bf4
    virtual void releaseCellAnime(void);  // ov003 0x0206b990
    virtual void initCellAnime(UnkStruct_FF8 *, UnkStruct_FFC *, u32, s16);  // ov007 0x02115c74
    virtual void unloadCellAnime();  // ov007 0x02115d54
    virtual void updateXform();  // ov007 0x02115d88

    fx32 deltaX() const { return this->posX - this->prevX; }
    fx32 deltaY() const { return this->posY - this->prevY; }
};

#endif

#endif
