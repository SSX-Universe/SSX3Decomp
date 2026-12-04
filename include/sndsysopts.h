#ifndef SNDSYSOPTS_H
#define SNDSYSOPTS_H

// The sound system's set-up values (SND 8). SNDSYS_getopts fills them with the defaults, SNDSYS_setopts
// applies them. Names from the PSP's SND 9 SNDSYSOPTS (cap, set, vec): the PS2 cap block is 0x20 bytes and
// the set block has 4 more bytes after `compatibility`, so the names are lined up by offset and checked
// against the values ps2soundman sets (48 SPU voices, 3 or 6 render modes, a heap threshold of 90).
// Size 0xE0.
struct SNDSYSOPTS {
    /* 0x00 */ char cap[0x20];
    /* 0x20 */ int packetbufsize;
    /* 0x24 */ unsigned int randomseed;
    /* 0x28 */ unsigned short maxbanks;
    /* 0x2A */ unsigned short outputrate;
    /* 0x2C */ unsigned short outputrateiopcpu;
    /* 0x2E */ unsigned char voicesmaincpu;
    /* 0x2F */ unsigned char voicesiopcpu;
    /* 0x30 */ unsigned char voicesspu;
    /* 0x31 */ unsigned char voicesds2dhw;
    /* 0x32 */ unsigned char voicesdsp;
    /* 0x33 */ char compatibility;
    /* 0x34 */ char unk34[8];
    /* 0x3C */ unsigned char stealequalpriorityvoices;
    /* 0x3D */ unsigned char usesse;
    /* 0x3E */ unsigned char useeax;
    /* 0x3F */ unsigned char loadiopmodules;
    /* 0x40 */ unsigned char resamplequality;
    /* 0x41 */ unsigned char iopcpuresamplequality;
    /* 0x42 */ unsigned char routemaincpufxtoiopcpu;
    /* 0x43 */ unsigned char routespufxtoiopcpu;
    /* 0x44 */ unsigned char emulationsubtype;
    /* 0x45 */ unsigned char initaram;
    /* 0x46 */ unsigned char maxstreams;
    /* 0x47 */ unsigned char outputchannels;
    /* 0x48 */ unsigned char outputlfe;
    /* 0x49 */ unsigned char outputspdifmode;
    /* 0x4A */ unsigned char dtsquality;
    /* 0x4B */ unsigned char sndheapthreshold;
    /* 0x4C */ unsigned char numrendermodes;
    /* 0x4D */ unsigned char useASIOdriver;
    /* 0x4E */ unsigned short rendermode[6];
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ unsigned int arampooladdr;
    /* 0x60 */ int arampoolsize;
    /* 0x64 */ void* fastramaddr;
    /* 0x68 */ int fastramsize;
    /* 0x6C */ char* iopmodulepath;
    /* 0x70 */ char unk70[0x58];
    /* 0xC8 */ int unkC8;
    /* 0xCC */ char unkCC[0x14];
};

#ifdef __cplusplus
extern "C" {
#endif

void SNDSYS_getopts(struct SNDSYSOPTS* options);
void SNDSYS_setopts(struct SNDSYSOPTS* options);

#ifdef __cplusplus
}
#endif

#endif /* SNDSYSOPTS_H */
