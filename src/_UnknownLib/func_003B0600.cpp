#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0600", GetFrame__Q24RCMP7DECODERUi);
#ifdef SKIP_ASM
// Reads the first chunk through the data callback if no codec has been chosen yet, then asks the codec for the frame.
RCMP::FRAME* RCMP::DECODER::GetFrame(unsigned int frameNumber)
{
    if (m_codec == 0) {
        if (m_FirstChunk == 0) {
            m_IData.m_GetDataFunc(this, m_IData.m_Streamer, &m_FirstChunk);
        }
    }
    FRAME* frame;
    if (m_codec != 0) {
        frame = m_codec->GetFrame(frameNumber);
    } else {
        frame = 0;
    }
    return frame;
}
#endif
