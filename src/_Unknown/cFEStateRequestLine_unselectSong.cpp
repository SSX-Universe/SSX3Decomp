#include "common.h"
#include "fe/festatebigradio.h"

INCLUDE_ASM("_Unknown/cFEStateRequestLine_unselectSong", unselectSong__19cFEStateRequestLinei);

#ifdef SKIP_ASM
void cFEStateRequestLine::unselectSong(int song)
{
    mPlaylist &= ~(1UL << song);
}
#endif
