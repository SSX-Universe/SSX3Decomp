// Descriptive file name (marked): the $I/$D stubs of sound/all_in_one_sound's static initialiser (PSP __sti__all_in_one_sound_cpp).
// The PS2 sound code was built as one unity translation unit too: GCC emits the unit's functions, its deferred
// helpers and the initialiser (all_in_one_sound, initialiser at 0x2B8818), then the deferred inline copies (the
// inline/ units from 0x2B9138), then these stubs, so they can't share a unit with the initialiser.
#include "common.h"
#include "intersect/nash.h"
#include "sound/icepick/worldsound.h"

INCLUDE_ASM("sound/all_in_one_sound_stubs", descend__H1Z20AudioOverlapCallback_CQ24nash4CellRCX01_v);
// The nash query template, instantiated below with the initialiser's source (which defines
// AudioOverlapCallback::operator(), inlined into it).

INCLUDE_ASM("sound/all_in_one_sound_stubs", func_002BAEE8);

#ifdef SKIP_ASM
// The initialiser's source, so the stubs can be compared (config/static_inits.txt names the symbols).
#include "sound/all_in_one_sound.cpp"

template void nash::Cell::descend(const AudioOverlapCallback& callback) const;
#endif
