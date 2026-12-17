// Out-of-line copies after the front-end unity unit's HUD run: ovstaterewardslist.h's inlines (pragma), and
// cOVState_AUTOSAVE's and cOVStateTrophy's deferred constructors and destructor. cOVState_AUTOSAVE's own code is
// fe/ovstateautosave (0x212138).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstaterewardslist.h"
#endif
#include "fe/ovstateautosave.h"
#include "fe/ovstaterewardslist.h"
#include "fe/ovstatetrophy.h"

INCLUDE_ASM("inline/ovstateautosave_222218", __16cOVState_REWARDSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_REWARDS::cOVState_REWARDS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstateautosave_222218", _$_17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
cOVState_AUTOSAVE::~cOVState_AUTOSAVE()
{
}
#endif

INCLUDE_ASM("inline/ovstateautosave_222218", onWidgetEvent__17cOVState_AUTOSAVEP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
}
#endif

INCLUDE_ASM("inline/ovstateautosave_222218", hideActionButtons__17cOVState_AUTOSAVEb);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::hideActionButtons(bool bHide)
{
}
#endif

INCLUDE_ASM("inline/ovstateautosave_222218", __17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
cOVState_AUTOSAVE::cOVState_AUTOSAVE() : cFEMemCard(0, 0)
{
}
#endif

INCLUDE_ASM("inline/ovstateautosave_222218", __14cOVStateTrophy);
#ifdef SKIP_ASM
cOVStateTrophy::cOVStateTrophy() : cOVState(0, kOVSTATE_NULL)
{
}
#endif

INCLUDE_ASM("inline/ovstateautosave_222218", __14cOVStateTrophyP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVStateTrophy::cOVStateTrophy(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
{
}
#endif

