#include "common.h"
#include "bx/bxstring.h"

// An unnamed record of strings that the LobbyMan constructor builds (at +0x260 and +0x2B0).
struct tUnknownLobbyStrings {
    tUnknownLobbyStrings();

    /* 0x00 */ cBXString Unknown00;
    /* 0x04 */ cBXString Unknown04;
    /* 0x08 */ cBXString Unknown08;
    /* 0x0C */ cBXString Unknown0C;
    /* 0x10 */ cBXString Unknown10;
    /* 0x14 */ cBXString Unknown14[4];
};

INCLUDE_ASM("_Unknown/cBXString_cBXString", __20tUnknownLobbyStrings);
#ifdef SKIP_ASM
tUnknownLobbyStrings::tUnknownLobbyStrings() {}
#endif
