#include "common.h"
#include "_UnknownLib/tUnknownSubtitle.h"
#include "movie/movieplayer.h"

void func_003B03A8(int* settings, int value);
void func_003B03B0(int* settings, int value);
void func_003B03B8(int* settings, int value);
void func_003B03C0(int* settings, int value);
void func_003B03C8(int* settings, int value);
void func_003B03D0(int* settings, int value);

INCLUDE_ASM("_UnknownLib/func_003AF0C8", Init__Q24RCMP17AV_SUBTITLE_ARRAYUiiiUiUi);
#ifdef SKIP_ASM
// Allocates count subtitles (array new: the count in a 0x10 byte header, then the elements), constructs each, sets
// the first one's frame number to 0, then gives each the position, the size and its index as string id (devvy:
// RCMP_AV_SUBTITLE_ARRAY::Init). Does not free earlier entries.
void RCMP::AV_SUBTITLE_ARRAY::Init(unsigned int count, int posX, int posY, unsigned int width, unsigned int height)
{
    int i = count - 1;
    unsigned int* raw = static_cast<unsigned int*>(RCMP::rcmp_sys.Alloc("", count * sizeof(tUnknownSubtitle) + 0x10, 0, 0, RCMP::rcmp_sys.Unknown8));
    tUnknownSubtitle* subtitles = reinterpret_cast<tUnknownSubtitle*>(reinterpret_cast<char*>(raw) + 0x10);
    raw[0] = count;
    tUnknownSubtitle* subtitle = subtitles;
    if (count != 0) {
        do {
            i--;
            InitSubtitle(subtitle);
            subtitle++;
        } while (i != -1);
    }
    Subtitles = subtitles;
    Count = count;
    if (count != 0) {
        func_003B03D0(reinterpret_cast<int*>(subtitles), 0);
    }
    for (unsigned int k = 0; k < Count; k++) {
        func_003B03A8(reinterpret_cast<int*>(&Subtitles[k]), posX);
        func_003B03B0(reinterpret_cast<int*>(&Subtitles[k]), posY);
        func_003B03B8(reinterpret_cast<int*>(&Subtitles[k]), width);
        func_003B03C0(reinterpret_cast<int*>(&Subtitles[k]), height);
        func_003B03C8(reinterpret_cast<int*>(&Subtitles[k]), k);
    }
}
#endif
