#ifndef SNDSYSOPTS_H
#define SNDSYSOPTS_H

// The sound system's set-up values (SND 8). SNDSYS_getopts fills them with the defaults, SNDSYS_setopts
// applies them. PSP type and field names (SND 9: SNDSYSOPTS is cap, set and vec); the PS2 sizes are from the asm
// (SNDSYS_getopts and SNDSYS_setopts copy exactly these blocks) and the field names are lined up by offset and
// checked against the values ps2soundman sets (48 SPU voices, 3 or 6 render modes, a heap threshold of 90).

// The settings block. 0x9C in the PSP build; the PS2 one has 4 more bytes after updateperiod. Size 0xA0.
struct SNDSYSSET {
    /* 0x00 */ int packetbufsize;
    /* 0x04 */ unsigned int randomseed;
    /* 0x08 */ unsigned short maxbanks;
    /* 0x0A */ unsigned short outputrate;
    /* 0x0C */ unsigned short outputrateiopcpu;
    /* 0x0E */ unsigned char voicesmaincpu;
    /* 0x0F */ unsigned char voicesiopcpu;
    /* 0x10 */ unsigned char voicesspu;
    /* 0x11 */ unsigned char voicesds2dhw;
    /* 0x12 */ unsigned char voicesdsp;
    /* 0x13 */ char compatibility;
    /* 0x14 */ float updateperiod; // SNDSYS_getopts defaults it to -1
    /* 0x18 */ int Unknown18;      // not in the PSP build; from here on each PSP offset is 4 less
    /* 0x1C */ unsigned char stealequalpriorityvoices;
    /* 0x1D */ unsigned char usesse;
    /* 0x1E */ unsigned char useeax;
    /* 0x1F */ unsigned char loadiopmodules;
    /* 0x20 */ unsigned char resamplequality;
    /* 0x21 */ unsigned char iopcpuresamplequality;
    /* 0x22 */ unsigned char routemaincpufxtoiopcpu;
    /* 0x23 */ unsigned char routespufxtoiopcpu;
    /* 0x24 */ unsigned char emulationsubtype;
    /* 0x25 */ unsigned char initaram;
    /* 0x26 */ unsigned char maxstreams;
    /* 0x27 */ unsigned char outputchannels;
    /* 0x28 */ unsigned char outputlfe;
    /* 0x29 */ unsigned char outputspdifmode;
    /* 0x2A */ unsigned char dtsquality;
    /* 0x2B */ unsigned char sndheapthreshold;
    /* 0x2C */ unsigned char numrendermodes;
    /* 0x2D */ unsigned char useASIOdriver;
    /* 0x2E */ unsigned short rendermode[6];
    /* 0x3A */ char Unknown3A[2];
    /* 0x3C */ unsigned int arampooladdr;
    /* 0x40 */ int arampoolsize;
    /* 0x44 */ void* fastramaddr;
    /* 0x48 */ int fastramsize;
    /* 0x4C */ char* iopmodulepath;
    /* 0x50 */ char* ASIOconfig;
    /* 0x54 */ void* snd2asio;
    /* 0x58 */ unsigned short virtualspkrcfg3d[6][6]; // speaker azimuths per channel count (SNDSYSI_init reads row 2)
};

// The callbacks (function pointers in the PSP build). Size 0x14.
struct SNDSYSVEC {
    /* 0x00 */ void* aramalloc;
    /* 0x04 */ void* aramfree;
    /* 0x08 */ void (*abortmsg)(char* msg);
    /* 0x0C */ void* profileenter;
    /* 0x10 */ void* profileleave;
};

// The output capabilities block (SNDSYSCAP in the PSP build, 0x1C there; PSP field names). The PS2 one is 0x20
// bytes: the render-mode count and list come after six more bytes, at 0x13 and 0x14 (SNDPLATFORM_outputcaps sets 6
// and the six modes there).
struct SNDSYSCAP {
    /* 0x00 */ unsigned short outputratemin;
    /* 0x02 */ unsigned short outputratemax;
    /* 0x04 */ unsigned char outputchannelsmin;
    /* 0x05 */ unsigned char outputchannelsmax;
    /* 0x06 */ unsigned char voicesmaincpumax;
    /* 0x07 */ unsigned char voicesiopcpumax;
    /* 0x08 */ unsigned char voicesspumax;
    /* 0x09 */ char Unknown09[3];       // the PSP has voicesds2dhwmax, voicesdspmax and eax here; the PS2 layout
    /* 0x0C */ unsigned char Unknown0C; // differs from here on: set to 0 (the PSP's numrendermodes offset)
    /* 0x0D */ char Unknown0D[6];
    /* 0x13 */ unsigned char numrendermodes;
    /* 0x14 */ unsigned short rendermode[6];
};

// Size 0xD4 (0xCC in the PSP build).
struct SNDSYSOPTS {
    /* 0x00 */ char cap[0x20];      // a SNDSYSCAP (see above); the PSP build has 0x1C bytes
    /* 0x20 */ struct SNDSYSSET set;
    /* 0xC0 */ struct SNDSYSVEC vec;
};

#ifdef __cplusplus
extern "C" {
#endif

// Copies the current options out (setting the defaults on the first call); returns the output capabilities.
int SNDSYS_getopts(struct SNDSYSOPTS* options);
// Applies the options; returns 0.
int SNDSYS_setopts(struct SNDSYSOPTS* options);

#ifdef __cplusplus
}
#endif

#endif /* SNDSYSOPTS_H */
