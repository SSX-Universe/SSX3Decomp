#include "common.h"
#include "visualfx/visualeffectsman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cVisualEffectsMan_construct", construct__17cVisualEffectsMan);
#ifdef SKIP_ASM
cVisualEffectsMan* cVisualEffectsMan::construct()
{
    return new ("PS2VisualEffectsMan", 0, 0) cPS2VisualEffectsMan;
}
#endif
