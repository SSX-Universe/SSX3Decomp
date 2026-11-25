#include "common.h"
#include "visualfx/aivisualeffectsman.h"
#include "bx/memman.h"

INCLUDE_ASM("visualfx/aivisualeffectsman", __19cAIVisualEffectsMan);
#ifdef SKIP_ASM
cAIVisualEffectsMan::cAIVisualEffectsMan()
{
    m_Avalanche = 0;
    gAIVisualEffectsMan = this;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", func_002F0388__Fv);
#ifdef SKIP_ASM
void func_002F0388() {}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", construct__19cAIVisualEffectsMan);
#ifdef SKIP_ASM
cAIVisualEffectsMan* cAIVisualEffectsMan::construct()
{
    return new ("PS2AIVisualEffectsMan", 0, 0) cPS2AIVisualEffectsMan;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", __22cPS2AIVisualEffectsMan);

INCLUDE_ASM("visualfx/aivisualeffectsman", func_002F0438);

