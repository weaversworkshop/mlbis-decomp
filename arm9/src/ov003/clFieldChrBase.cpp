// objdiff-target: build/delinks/_dsd_gap@ov003_3.o

#include "ov003/clFieldChrBase.h"

extern "C" {

#include <nitro.h>

#include "itcm/cpu_mem.h"

} // extern "C"

// --- Function Definitions --- //

// MATCHED 100%
clFieldChrBase::clFieldChrBase(clFieldBase * field, u8 id, UnkStruct_0206b0f4 * spawn, u32 param4) {
    cpu_fill32(&this->field10, 0, sizeof(this->field10));
    this->field10.fieldbc = this;

    this->field10.fieldac_0 = 1;

    this->field = field;
    this->id = id;
    this->fieldd3 = 0;

    this->screen = (field != NULL) ? field->unk_virtual_04() : 0; 

    if (spawn == NULL) {
        return;
    }

    this->active = (spawn->field10_1 & param4);
}

// MATCHED 100%
clFieldChrBase::~clFieldChrBase() {}

// MATCHED 100%
void clFieldChrBase::savePrevState() {}

// MATCHED 100%
void clFieldChrBase::cancelActions() {
    this->field10.fieldac_1 = 0;
    this->field10.fieldb8 = 0;
}

// MATCHED 100%
void clFieldChrBase::pause() {
    this->field10.fieldac_2 = 1;
}

// MATCHED 100%
void clFieldChrBase::resume() {
    this->field10.fieldac_2 = 0;
}

// MATCHED 100%
void clFieldChrBase::saveCellAnime() {
    this->field08 = this;
}

// MATCHED 100%
void clFieldChrBase::restoreCellAnime() {}

// MATCHED 100%
u32 clFieldChrBase::getChrType() { return 10; }
