#include "common.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("_Unknown/func_002E27E8", getHaloRadius__10cLensFxMani);
#ifdef SKIP_ASM
// The radius of a halo of the given type (bits 4-6 of its flags); the halo render code uses the same values.
float cLensFxMan::getHaloRadius(int type)
{
    switch (type) {
    case 0x10:
        return 180.0f;
    case 0x20:
        return 100.0f;
    case 0x40:
        return 350.0f;
    }
    return 0.0f;
}
#endif
