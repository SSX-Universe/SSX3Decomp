#include "common.h"

INCLUDE_ASM("_Unknown/func_00372AA0", func_00372AA0);
#ifdef SKIP_ASM
// A set of eight records the unnamed class shares, filled in the first time an object is made (unnamed).
struct tUnknownSharedRecord {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    char Unknown20[0x10];
};
struct tUnknownSharedOwner {
    /* 0x0 */ void* VTable;
};
extern char D_00493038[]; // the class vtable
extern tUnknownSharedRecord D_00504560[8];
extern int D_004A4208; // gp + 0x1118
extern int D_004A420C;
extern int D_004A4210;
extern int D_004A4214;
extern int D_004A423C; // set once D_00504560 is filled in

extern "C" tUnknownSharedOwner* func_00372AA0(tUnknownSharedOwner* self)
{
    self->VTable = D_00493038;
    if (!D_004A423C) {
        for (int i = 0; i < 8; i++) {
            D_00504560[i].Unknown1C = D_004A4214;
            D_00504560[i].Unknown10 = D_004A4208;
            D_00504560[i].Unknown14 = D_004A420C;
            D_00504560[i].Unknown18 = D_004A4210;
            D_00504560[i].Unknown08 = 1.0f;
            D_00504560[i].Unknown0C = 0;
            D_00504560[i].Unknown00 = 0;
            D_00504560[i].Unknown04 = 0;
        }
        D_004A423C = 1;
    }
    return self;
}
#endif
