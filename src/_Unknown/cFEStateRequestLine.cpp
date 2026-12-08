#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatebigradio.h"
#endif
#include "fe/festatebigradio.h"

// Out-of-line copies of the inlines in fe/festatebigradio.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cFEStateRequestLine", _$_19cFEStateRequestLine);
#ifdef SKIP_ASM
cFEStateRequestLine::~cFEStateRequestLine()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRequestLine", isInStore__19cFEStateRequestLine);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", countBits__19cFEStateRequestLineUl);
#ifdef SKIP_ASM
int cFEStateRequestLine::countBits(unsigned long bits)
{
    int num = 0;

    for (int i = 0; i < 64; i++) {
        num += (bits >> i) & 1;
    }
    return num;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRequestLine", selectSong__19cFEStateRequestLinei);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", unselectSong__19cFEStateRequestLinei);
#ifdef SKIP_ASM
void cFEStateRequestLine::unselectSong(int song)
{
    mPlaylist &= ~(1UL << song);
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRequestLine", isEmptyPlaylist__19cFEStateRequestLine);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", isOnlySongInPlaylist__19cFEStateRequestLinei);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", isSongSelected__19cFEStateRequestLinei);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", getNumSongsInPlaylist__19cFEStateRequestLine);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", isSongOwned__19cFEStateRequestLinei);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", ownSong__19cFEStateRequestLinei);

INCLUDE_ASM("_Unknown/cFEStateRequestLine", getNumOwnedSongs__19cFEStateRequestLine);
