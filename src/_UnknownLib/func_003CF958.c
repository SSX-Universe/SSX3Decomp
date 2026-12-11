#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF958", SFILTER_echorestore);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    int Unknown1C;
    void* Unknown20; // memory the object owns
} tUnknownOwner;

void SNDMEMI_free__FPv(void* memory);

// Frees the object's memory, if it has any.
void SFILTER_echorestore(tUnknownOwner* owner)
{
    if (owner->Unknown20) {
        SNDMEMI_free__FPv(owner->Unknown20);
        owner->Unknown20 = 0;
        owner->Unknown1C = 0;
    }
}
#endif
