#include "common.h"
#include "_UnknownLib/avsubtitle.h"
#include "movie/movieplayer.h"

inline void* operator new(unsigned int, void* where) { return where; }

INCLUDE_ASM("_UnknownLib/func_003AF0C8", Init__Q24RCMP17AV_SUBTITLE_ARRAYUiiiUiUi);
#ifdef SKIP_ASM
// Allocates count subtitles (array new: the count in a 0x10 byte header, then the elements), constructs each, sets
// the first one's frame number to 0, then gives each the position, the size and its index as string id (PSP name).
// Does not free earlier entries.
void RCMP::AV_SUBTITLE_ARRAY::Init(unsigned int count, int posX, int posY, unsigned int width, unsigned int height)
{
    int i = count - 1;
    unsigned int* raw = static_cast<unsigned int*>(RCMP::rcmp_sys.Alloc("", count * sizeof(RCMP::AV_SUBTITLE) + 0x10, 0, 0, RCMP::rcmp_sys.Unknown8));
    RCMP::AV_SUBTITLE* subtitles = reinterpret_cast<RCMP::AV_SUBTITLE*>(reinterpret_cast<char*>(raw) + 0x10);
    raw[0] = count;
    RCMP::AV_SUBTITLE* subtitle = subtitles;
    if (count != 0) {
        do {
            i--;
            new (subtitle) RCMP::AV_SUBTITLE;
            subtitle++;
        } while (i != -1);
    }
    mSubTitle = subtitles;
    mNumberOfSubtitle = count;
    if (count != 0) {
        subtitles->SetFrameNumber(0);
    }
    for (unsigned int k = 0; k < mNumberOfSubtitle; k++) {
        mSubTitle[k].SetPosX(posX);
        mSubTitle[k].SetPosY(posY);
        mSubTitle[k].SetWidth(width);
        mSubTitle[k].SetHeight(height);
        mSubTitle[k].SetStrID(k);
    }
}
#endif
