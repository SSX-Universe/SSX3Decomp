#include "common.h"
#include "movie/movieplayer.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AF020", _$_Q24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
// 96.90%: same code; the first free call keeps the rcmp_sys address in v0 where retail uses v1
// (docs/problematic_functions.md).
// Deletes the entries (freed through the movie library's free function) and clears the count.
RCMP::AV_SUBTITLE_ARRAY::~AV_SUBTITLE_ARRAY()
{
    if (mSubTitle) {
        delete[] mSubTitle;
        mSubTitle = 0;
    }
    mNumberOfSubtitle = 0;
}
#endif
