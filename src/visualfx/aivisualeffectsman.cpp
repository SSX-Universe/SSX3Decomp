#include "common.h"
#include "visualfx/aivisualeffectsman.h"
#include "visualfx/avalanche.h"
#include "bx/memman.h"

INCLUDE_ASM("visualfx/aivisualeffectsman", aivisualEffectsMan__Fv);
#ifdef SKIP_ASM
cAIVisualEffectsMan* aivisualEffectsMan()
{
    return gAIVisualEffectsMan;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", __19cAIVisualEffectsMan);
#ifdef SKIP_ASM
cAIVisualEffectsMan::cAIVisualEffectsMan()
{
    m_Avalanche = 0;
    gAIVisualEffectsMan = this;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", commonUpdate__19cAIVisualEffectsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
// Empty in retail (cVisualEffectsMan has its own commonUpdate).
void cAIVisualEffectsMan::commonUpdate(eRenderStateQueryId id) {}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", construct__19cAIVisualEffectsMan);
#ifdef SKIP_ASM
cAIVisualEffectsMan* cAIVisualEffectsMan::construct()
{
    return new ("PS2AIVisualEffectsMan", 0, 0) cPS2AIVisualEffectsMan;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", __22cPS2AIVisualEffectsMan);
#ifdef SKIP_ASM
cPS2AIVisualEffectsMan::cPS2AIVisualEffectsMan()
{
    m_Avalanche = new ("Avalanche", 0, 0) cAvalanche;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", _$_22cPS2AIVisualEffectsMan);
#ifdef SKIP_ASM
cPS2AIVisualEffectsMan::~cPS2AIVisualEffectsMan()
{
    delete m_Avalanche;
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", update__22cPS2AIVisualEffectsMan);
#ifdef SKIP_ASM
void cPS2AIVisualEffectsMan::update()
{
    m_Avalanche->update();
}
#endif

INCLUDE_ASM("visualfx/aivisualeffectsman", render__22cPS2AIVisualEffectsMan);
#ifdef SKIP_ASM
void cPS2AIVisualEffectsMan::render()
{
    m_Avalanche->render();
}
#endif
