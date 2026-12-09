#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B05C0", func_003B05C0__FPQ24RCMP7DECODER);
#ifdef SKIP_ASM
// Asks the decoder's codec for its frame rate (CODEC::GetFrameRate), 0 when there is none.
float func_003B05C0(RCMP::DECODER* decoder)
{
    float result;
    if (decoder->m_codec != 0) {
        result = decoder->m_codec->GetFrameRate();
    } else {
        result = 0.0f;
    }
    return result;
}
#endif
