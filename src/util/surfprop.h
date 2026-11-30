#ifndef UTIL_SURFPROP_H
#define UTIL_SURFPROP_H

#include "vector.h"

// The kinds of surface a rider can be on (PSP names and values).
enum eSurfaceType {
    eST_Undefined = -1,
    eST_Default = 0,
    eST_Snow_Packed = 0,
    eST_Snow_Loose = 1,
    eST_Snow_Powder = 2,
    eST_Snow_DeepPowder = 3,
    eST_Ice_Surface = 4,
    eST_Water_Surface = 5,
    eST_Slush_Surface = 6,
    eST_Rock_Surface = 7,
    eST_Gravel_Surface = 8,
    eST_Wood_Surface = 9,
    eST_Metal_Surface = 10,
    eST_Glass_Surface = 11,
    eST_Sand_Surface = 12,
    eST_Impassable = 13,
    eST_BlackIce = 14,
    eST_Grass = 15,
    eST_Pavement = 16,
    eST_Concrete = 17,
    eST_Rock_WipeOut = 18,
    eST_Num = 19,
};

// The properties of one surface type. Size 0xB0; only the members used by decompiled code are declared.
struct tSurfData {
    /* 0x00 */ float Gravity;
    /* 0x04 */ float TerminalVelocity;
    /* 0x08 */ float Dig;
    /* 0x0C */ float MaxLeanAngle;
    /* 0x10 */ float AirHeight;
    /* 0x14 */ float PowderDepth1G;
    /* 0x18 */ float PowderDepth3G;
    /* 0x1C */ float PowderDamping;
    /* 0x20 */ char Unknown20[0x70];
    /* 0x90 */ t2Vector SlipFriction[4]; // PSP name
};

#endif /* UTIL_SURFPROP_H */
