#ifndef OV004_CL_F_DFX_H
#define OV004_CL_F_DFX_H

#include "types.h"

#ifdef __cplusplus

#include "main/clDfxSys.h"

#include "ov004/clFieldChr.h"

class clFxCoord {
public:
    u8 pad_00[0x14];
    clFieldCellAnime * field14;

    void func_ov006_02123704(u32, u32, u32);  // ov006 0x02123704
    void func_ov006_021237ac(clFieldChr *, u32, u32, u32);  // ov006 0x021237ac
};

class clFDfx : public clDfxEx, public clFxCoord {
public:
};

#endif

#endif
