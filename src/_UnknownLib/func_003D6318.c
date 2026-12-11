#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D6318", PATHI_fade);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[4];
    char Unknown04;
    char Unknown05[8];
    char Unknown0D;
    char Unknown0E;
    char Unknown0F[0x54 - 0xF];
    void* Unknown54;
} tUnknownObject;

void pathxSND_fade(void* target, int value, int arg2, int arg3);

// Sets the object's level (a percentage of its scale) on its target (PATHI_startVolumeFade).
void PATHI_fade(tUnknownObject* object, int level, int arg2)
{
    int x;
    object->Unknown0E = level;
    x = (level * object->Unknown04) / 100;
    object->Unknown0D = 0;
    pathxSND_fade(object->Unknown54, x, arg2, 1);
}
#endif
