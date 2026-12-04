#include "common.h"
#include "stream.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstovrhd", SNDSTRM_overheadtap);
#ifdef SKIP_ASM
// Bytes a stream with taps taps needs, plus a packet player for channels channels.
int SNDSTRM_overheadtap(int taps, int channels)
{
    int size = taps * 0x28 + 0x138;
    return size + SNDPKTPLAY_overhead(channels);
}
#endif

INCLUDE_ASM("snd/cmn/sstovrhd", SNDSTRM_overhead);
#ifdef SKIP_ASM
// A stream's packet-player memory plus its file stream (two extra requests, one filter, one tap).
int SNDSTRM_overhead(int taps, int channels)
{
    int size = SNDSTRM_overheadtap(taps, channels);
    return size + STREAM_overhead(taps + 2, 1, 1);
}
#endif
