// cFEStateNetHelpPopup's default constructor, destructor, onLoseTransition and member setters, which retail keeps
// together after cFEStateNetCreateRoomPopup's inline copies. Written out of line here.
#include "common.h"
#include "fe/festatenethelppopup.h"

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", __20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
cFEStateNetHelpPopup::cFEStateNetHelpPopup() : cUIState(0)
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", _$_20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
cFEStateNetHelpPopup::~cFEStateNetHelpPopup()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", onLoseTransition__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
bool cFEStateNetHelpPopup::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", setScreenName__20cFEStateNetHelpPopupUi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::setScreenName(unsigned int stringID)
{
    muiScreenName = stringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", setBottomText__20cFEStateNetHelpPopupUi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::setBottomText(unsigned int stringID)
{
    muiBottomText = stringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", setReferEventsToParent__20cFEStateNetHelpPopupi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::setReferEventsToParent(int refer)
{
    mbReferEventsToParent = refer;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup", getReferEventsToParent__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
int cFEStateNetHelpPopup::getReferEventsToParent()
{
    return mbReferEventsToParent;
}
#endif
