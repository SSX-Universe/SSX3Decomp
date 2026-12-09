#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashquery.h"
#include "sound/icepick/worldsound.h"

INCLUDE_ASM("_Unknown/func_002B83F8", help__Q34nash5privyt11QueryHelper3Z20AudioOverlapCallbackZ20AudioOverlapCallbackZ18PointProximityTestRC20AudioOverlapCallbackT1RC18PointProximityTestPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
// The grown cell test, inlined into help in retail.
inline nash::ProximityResult PointProximityTest::operator()(const nash::CellKey& key) const
{
    float size = ipow2f(key.level);
    const t4Vector& p = *point;
    if (p.x < (key.x - 0.2f) * size || (key.x + 1 + 0.2f) * size < p.x || p.y < (key.y - 0.2f) * size
        || (key.y + 1 + 0.2f) * size < p.y || p.z < (key.z - 0.2f) * size || (key.z + 1 + 0.2f) * size < p.z) {
        return nash::outside;
    }
    return nash::crossing;
}
inline void AudioOverlapCallback::operator()(const nash::Cell& cell) const
{
    for (nash::Node* n = cell.nodesinside[2].head; n; n = n->next) {
        tInstanceAudio* audio = static_cast<tInstanceAudio*>(n);
        if (audio->Unknown08 == 5) {
            list->overlaps[list->numoverlaps++] = audio;
        }
    }
}
template class nash::privy::QueryHelper<AudioOverlapCallback, AudioOverlapCallback, PointProximityTest>;
#endif
