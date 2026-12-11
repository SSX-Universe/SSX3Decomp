#ifndef SNDMIXCONFIG_H
#define SNDMIXCONFIG_H

/* Shared by snd.h (C++) and sndfilter.h (C). */

// The settings MIX_create creates the software mixer with (names unknown). Size 0xC.
struct MIXCONFIG {
    /* 0x0 */ int Unknown0;           // the output rate
    /* 0x4 */ unsigned char Unknown4; // the number of voices (sso.set.voicesmaincpu)
    /* 0x5 */ unsigned char Unknown5; // the number of buses (the output channels, LFE included)
    /* 0x6 */ unsigned char Unknown6;
    /* 0x8 */ void (*Unknown8)(void* voice); // SNDDRV_freegroupvoice
};

#endif
