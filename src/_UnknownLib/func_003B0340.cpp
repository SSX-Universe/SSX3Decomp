#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B0340", func_003B0340);
#ifdef SKIP_ASM
struct tUnknown003B0340 {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    unsigned int Unknown10;
    unsigned int Unknown14;
    int Unknown18;
    int Unknown1C;
    int Unknown20;
    unsigned char Unknown24;
    unsigned char Unknown25;
    unsigned char Unknown26;
    unsigned char Unknown27;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
};

// Fills in the default settings (name unknown) and returns the object.
extern "C" tUnknown003B0340* func_003B0340(tUnknown003B0340* self)
{
    self->Unknown00 = 0x20;
    self->Unknown04 = 0x15E;
    self->Unknown08 = 0x258;
    self->Unknown0C = 0x32;
    self->Unknown14 = 0xFFFFFFFF;
    self->Unknown27 = 0xFF;
    self->Unknown1C = 2;
    self->Unknown10 = 0xFFFFFFFF;
    self->Unknown24 = 0xFF;
    self->Unknown25 = 0xFF;
    self->Unknown26 = 0xFF;
    self->Unknown18 = 2;
    self->Unknown20 = 0;
    self->Unknown28 = 0;
    self->Unknown2C = 0;
    self->Unknown30 = 0;
    return self;
}
#endif
