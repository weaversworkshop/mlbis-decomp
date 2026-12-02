// objdiff-target: build/delinks/_dsd_gap@ov003_3.o

#include "ov003/clGuideMapChr.h"

// --- Function Definitions --- //

// MATCHED 100%
clGuideMapChr::clGuideMapChr(clFieldBase * field, u8 id, UnkStruct_0206b0f4 * spawn, u32 param4) : clFieldChrBase(field, id, spawn, param4) {
    this->cellAnime = 0;

    this->posX = 0;
    this->posY = 0;

    if (spawn == NULL) {
        return;
    }

    this->posX = spawn->x << FX32_SHIFT;
    this->posY = spawn->y << FX32_SHIFT;
}

// MATCHED 100%
clGuideMapChr::~clGuideMapChr() {
    this->releaseCellAnime();
}

// MATCHED 100%
void clGuideMapChr::releaseCellAnime() {
    delete this->cellAnime;
    this->cellAnime = NULL;
}
