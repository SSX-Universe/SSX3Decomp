// The PS2 movie codec's chunk tags. NASCAR 2005's compile_units.tsv (mitsevox/nflstreet2 references, line 779) has a
// one-function rcmp_mad_codec_chunk_types.cpp right after rcmp_mad_codec.cpp, holding
// MAD_CODEC_is_chunk_for_codec__4RCMPUi (52 bytes): the same check against a codec's chunk tags. Here the file
// follows rcmp_ps2_sony_codec; the PS2 name is formed like PS2_SONY_CODEC_create (that file's factory).
#include "common.h"
#include "movie/movieplayer.h"

extern const int kSonyCodecChunkTags[]; // descriptive name: the codec's two chunk tags, "MPCh" and "MPCd"

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec_chunk_types", PS2_SONY_CODEC_is_chunk_for_codec__4RCMPUi);
#ifdef SKIP_ASM
// Whether a stream block's tag is one of the codec's chunks.
int RCMP::PS2_SONY_CODEC_is_chunk_for_codec(unsigned int tag)
{
    unsigned int i;
    for (i = 0; i < 2; i++) {
        if (kSonyCodecChunkTags[i] == static_cast<int>(tag)) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_RODATA("decoder/ps2/rcmp_ps2_sony_codec_chunk_types", kSonyCodecChunkTags);
#ifdef SKIP_ASM
const int kSonyCodecChunkTags[2] = {'MPCh', 'MPCd'};
#endif

