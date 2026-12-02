#ifndef OV003_CL_FIELD_CELL_ANIME_H
#define OV003_CL_FIELD_CELL_ANIME_H

#include "types.h"

#ifdef __cplusplus

#include "main/clCellAnimeML3.h"

typedef struct {
    u16 field00;
    u16 field02;
    u16 field04;
    u16 field06;
    union {
        u16 field08;
        struct {
            u8 field08_0 : 1;  // +0x8
            u8 field08_1 : 2;
            u8 field08_3 : 1;
            u8 field08_4 : 1;
            u8 field08_5 : 1;
            u8 : 2;
        };
    };
} FieldAnimeRes;

class clFieldCellAnime : public nsObjSys::clCellAnimeML3 {
public:
    union {
        s32 ofsZ;  // +0xb8
        struct {
            u32 ofsZ_0 : 6;  // +0xb8
            u32 ofsZ_6 : 22;
            u32 ofsZ_28 : 4;
        };
    };
    union {
        u32 basePriorityW;  // +0xbc
        u8 basePriority[4];  // +0xbc
    };
    union {
        u16 fieldc0;
        struct {
            u16 fieldc0_0 : 4;  // +0xc0
            u16 fieldc0_4 : 2;
            u16 fieldc0_6 : 2;
            u16 : 8;
        };
        struct {
            struct {
                u8 fieldc0_0b : 1;  // +0xc0
                u8 fieldc0_1 : 1;
                u8 fieldc0_2 : 1;
                u8 fieldc0_3 : 1;
                u8 flipX : 1;
                u8 flipY : 1;
                u8 mtxDirty : 1;
                u8 identity : 1;
            };
            u8 usePlttBuf;  // +0xc1
        };
    };
    u16 rot;  // +0xc2
    fx32 scaleX;  // +0xc4
    fx32 scaleY;  // +0xc8
    fx32 ofsX;  // +0xcc
    fx32 ofsY;  // +0xd0
    s16 baseSpeed;  // +0xd4
    u8 pad_d6[0x2];

    clFieldCellAnime();  // C2 0x02069ddc C1 0x02069e38
    virtual ~clFieldCellAnime();  // D1 0x02069e94 D0 0x02069ea8 D2 0x02069ec4
    virtual void initWithHandles(VramHandle *, VramHandle *, u32, YanaRes *, u32 *, u32 *, u16 *);  // 0x0206a914
    virtual void initAlloc(u32, u32, nsObjSys::clVramManBase *, nsObjSys::clVramManBase *, YanaRes *, u32 *, u32 *, u16 *);  // 0x0206a4b8
    virtual void update(void);  // 0x0206a888
    virtual void setPriority(u32, u8);  // 0x0206a8e4
    virtual void setAllPriority(u32);  // 0x0206a8b8
    virtual void setAlpha(u32);  // 0x0206a90c
    virtual u32 getPolygonAttrMisc(void);  // 0x0206a8b0
    virtual void reset(void);  // 0x02069ed8
    virtual void updateXform(void);  // 0x02069f10
    virtual void func_ov003_0206a720(s32, s32);  // 0x0206a720
    virtual void setBasePriority(u32, u8);  // 0x0206a8f8
    virtual void setBasePriorityWord(u32);  // 0x0206a904
    virtual void setAllBasePriority(u32);  // 0x0206a8cc
    virtual void copyState(clFieldCellAnime *);  // 0x0206a68c

    void initAllocFront(u32, nsObjSys::clVramManBase *, nsObjSys::clVramManBase *, YanaRes *, u32 *, u32 *, u16 *);  // 0x0206a4fc
    void initAllocEx(u32, u32, u32, nsObjSys::clVramManBase *, nsObjSys::clVramManBase *, YanaRes *, u32 *, u32 *, u16 *);  // 0x0206a53c
};

class clFieldSysCellAnime : public clFieldCellAnime {
public:
    u16 lifeTimer;  // +0xd8
    struct {
        u16 hideReq : 1;  // +0xda
        u16 fieldda_1 : 1;
        u16 releaseOnHide : 1;
        u16 : 13;
    };

    clFieldSysCellAnime();  // C1 0x0206a72c
    virtual ~clFieldSysCellAnime();  // D1 0x0206a778 D0 0x0206a78c
    virtual void reset(void);  // 0x0206a7a8
    virtual void updateXform(void);  // 0x0206a7e4
};

extern "C" {

FieldAnimeRes * getFieldAnimeRes(u32);  // ov003 0x0206a048
u32 * func_ov003_0206a0e8(u32);  // ov003 0x0206a0e8
void parkScreen(u32);  // ov003 0x0206a218
void parkCount(nsObjSys::clCellAnime *, u32);  // ov003 0x0206a2ec
void unparkAll(void);  // ov003 0x0206a344
void flushLoads(u32, u32, nsObjSys::clCellAnime *);  // ov003 0x0206a3c4

}

extern CellAnimeList parkedCellAnimeList;

#endif

#endif
