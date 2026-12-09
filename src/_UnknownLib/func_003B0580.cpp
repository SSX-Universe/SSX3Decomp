#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0580", GetCurrentFrameNumber__Q24RCMP7DECODER);
#ifdef SKIP_ASM
unsigned int RCMP::DECODER::GetCurrentFrameNumber()
{
    unsigned int frame;
    if (m_codec != 0) {
        frame = m_codec->GetCurrentFrameNumber();
    } else {
        frame = 0;
    }
    return frame;
}
#endif
