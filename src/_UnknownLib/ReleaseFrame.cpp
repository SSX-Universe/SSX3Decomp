#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/ReleaseFrame", ReleaseFrame__Q24RCMP7DECODERPQ24RCMP5FRAME);
#ifdef SKIP_ASM
void RCMP::DECODER::ReleaseFrame(FRAME* frame)
{
    m_codec->ReleaseFrame(frame);
}
#endif
