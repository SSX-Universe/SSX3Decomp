#include "common.h"
#include "movie/movieplayer.h"

namespace RCMP {
// A subtitle (0x34 bytes). Only its destructor matters here.
class AV_SUBTITLE {
public:
    ~AV_SUBTITLE() {}
    static void operator delete[](void* ptr) { rcmp_sys.Free(ptr); }

    char Unknown00[0x34];
};

// The subtitle array of a movie: the entries and their count.
class AV_SUBTITLE_ARRAY {
public:
    ~AV_SUBTITLE_ARRAY();
    static void operator delete(void* ptr) { rcmp_sys.Free(ptr); }

    /* 0x0 */ AV_SUBTITLE* mSubTitle;
    /* 0x4 */ int mNumberOfSubtitle;
};
}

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
