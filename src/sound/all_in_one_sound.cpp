// The sound code's unity translation unit (PSP __sti__all_in_one_sound_cpp): the PS2 built the sound/*.cpp files as one
// unit, too. This file holds what GCC emits at the end of it after the files' own functions: the deferred helpers
// and template instantiations (the debug-print stub, a nash query template, bxLogPrint), and the unit's static initialiser (its symbol is named through
// config/static_inits.txt). The deferred inline copies follow in the inline/ units, then the initialiser's $I/$D
// stubs (sound/all_in_one_sound_stubs).
#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashquery.h"
#include "sound/icepick/worldsound.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterquery.h"
#include "debug.h"

INCLUDE_ASM("sound/all_in_one_sound", func_002B83B8__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_002B83B8(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("sound/all_in_one_sound", help__Q34nash5privyt11QueryHelper3Z20AudioOverlapCallbackZ20AudioOverlapCallbackZ18PointProximityTestRC20AudioOverlapCallbackT1RC18PointProximityTestPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
// The grown cell test, inlined into help in retail.
inline nash::ProximityResult PointProximityTest::operator()(const nash::CellKey& key) const
{
    float size = ipow2f(key.level);
    const t4Vector& p = *point;
    if (p.Vector.X < (key.x - 0.2f) * size || (key.x + 1 + 0.2f) * size < p.Vector.X || p.Vector.Y < (key.y - 0.2f) * size
        || (key.y + 1 + 0.2f) * size < p.Vector.Y || p.Vector.Z < (key.z - 0.2f) * size || (key.z + 1 + 0.2f) * size < p.Vector.Z) {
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

INCLUDE_ASM("sound/all_in_one_sound", func_002B8818);
#ifdef SKIP_ASM
// The static initialiser at the end of the sound code, which GCC builds from cfm_sav.h's colours and
// worldpainterquery.h's statics. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("sound/all_in_one_sound", bxLogPrint);
#ifdef SKIP_ASM
void bxLogPrint(const char* fmt, ...)
{
}
#endif
