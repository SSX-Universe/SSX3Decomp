#include "common.h"
#include "cfm_sav.h"
#include "worldpainter/worldpainterquery.h"

#ifdef SKIP_ASM
// VU1 microprogram entry points (VU memory addresses).
extern char D_2400[];
extern char D_2270[];
extern char D_22C8[];

// A shared one-quadword DMA packet: a zero doubleword, then a VIF MSCAL of a VU1 microprogram (no source name).
// world/ps2chunkresolve chains them by reference.
struct tUnknownMscalPacket {
    tUnknownMscalPacket(const char* program)
    {
        Dword[0] = 0;
        Dword[1] = static_cast<unsigned long>((reinterpret_cast<unsigned int>(program) >> 3) | 0x14000000) << 32;
    }

    unsigned long Dword[2];
} __attribute__((aligned(16)));

// Defined after cfm_sav.h colours and worldpainterquery.h statics, as in retail (DevvyDont: world/wscriptcache).
tUnknownMscalPacket gChunkResolveTagA(D_2400);
tUnknownMscalPacket gChunkResolveTagB(D_2270);
tUnknownMscalPacket gChunkResolveTagC(D_22C8);
#endif

INCLUDE_ASM("_Unknown/func_003AD290", func_003AD290__Fii);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the colours, the world painter statics and the packets above.
// Its symbol gets this name through config/static_inits.txt (scripts/rename_static_init.py); its stub
// func_003ADDA0 is another _Unknown file.
#endif
