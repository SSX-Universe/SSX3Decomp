#include "common.h"
#include "intersect/nash.h"
#include "sound/icepick/worldsound.h"

INCLUDE_ASM("_Unknown/func_002BADD0", descend__H1Z20AudioOverlapCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
// Inlined into descend: the audio instances are the cell's typed space nodes (nodesinside[2]) of type 5.
inline void AudioOverlapCallback::operator()(const nash::Cell& cell) const
{
    for (nash::Node* n = cell.nodesinside[2].head; n; n = n->next) {
        tInstanceAudio* audio = static_cast<tInstanceAudio*>(n);
        if (audio->Unknown08 == 5) {
            list->overlaps[list->numoverlaps++] = audio;
        }
    }
}

template void nash::Cell::descend(const AudioOverlapCallback& callback) const;
#endif
