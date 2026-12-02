#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstaterewardslist.h"
#endif
#include "fe/ovstateautosave.h"
#include "fe/ovstaterewardslist.h"
#include "fe/ovstatetrophy.h"

INCLUDE_ASM("fe/ovstateautosave", __16cOVState_REWARDSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_REWARDS::cOVState_REWARDS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstateautosave", _$_17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
cOVState_AUTOSAVE::~cOVState_AUTOSAVE()
{
}
#endif

INCLUDE_ASM("fe/ovstateautosave", onWidgetEvent__17cOVState_AUTOSAVEP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::onWidgetEvent(cUIThing* thing, unsigned int event)
{
}
#endif

INCLUDE_ASM("fe/ovstateautosave", hideActionButtons__17cOVState_AUTOSAVEb);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::hideActionButtons(bool hide)
{
}
#endif

INCLUDE_ASM("fe/ovstateautosave", __17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
cOVState_AUTOSAVE::cOVState_AUTOSAVE() : cFEMemCard(0, 0)
{
}
#endif

INCLUDE_ASM("fe/ovstateautosave", __14cOVStateTrophy);
#ifdef SKIP_ASM
cOVStateTrophy::cOVStateTrophy() : cOVState(0, kOVSTATE_NULL)
{
}
#endif

INCLUDE_ASM("fe/ovstateautosave", __14cOVStateTrophyP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVStateTrophy::cOVStateTrophy(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
{
}
#endif

