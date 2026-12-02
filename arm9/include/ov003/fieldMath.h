#ifndef OV003_FIELD_MATH_H
#define OV003_FIELD_MATH_H

#include "types.h"

#include <nitro.h>

fx32 ellipseCircumference(fx32, fx32);  // ov003 0x0206b9bc
fx32 vecLength2D(fx32, fx32);  // ov003 0x0206ba54
void dir8ToVec(u32, fx32, fx32 *, fx32 *);  // ov003 0x0206bae4
void clampVecLength3D(fx32, fx32, fx32, fx32, fx32 *, fx32 *, fx32 *);  // ov003 0x0206bb50
void clampVecLength2D(fx32, fx32, fx32, fx32 *, fx32 *);  // ov003 0x0206bc98

#endif
