#include "common.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "fe/festatelodge.h"
#include "bx/hashname.h"
#include "be/beintplayer.h"
#include "be/be.h"

INCLUDE_ASM("_Unknown/cFEStateLodge_onWidgetCreate", onWidgetCreate__13cFEStateLodgeP8cUIThing);
#ifdef SKIP_ASM
// Numbers the lodge menu's options and titles the screen after the last hub's peak.
void cFEStateLodge::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->getHashName();
    if (hash == GetHashValue32("option_0")) {
        widget->setMiscData(0);
    } else if (hash == GetHashValue32("option_1")) {
        widget->setMiscData(1);
    } else if (hash == GetHashValue32("option_2")) {
        widget->setMiscData(2);
    } else if (hash == GetHashValue32("option_3")) {
        widget->setMiscData(3);
    } else if (hash == GetHashValue32("option_4")) {
        widget->setMiscData(4);
    } else if (hash == GetHashValue32("option_5")) {
        widget->setMiscData(5);
    } else if (hash == GetHashValue32("option_5b")) {
        widget->setMiscData(8);
    } else if (hash == GetHashValue32("option_6")) {
        widget->setMiscData(6);
    } else if (hash == GetHashValue32("option_7")) {
        widget->setMiscData(7);
        widget->setStatic(true);
        widget->setVisible(false);
    } else if (hash == GetHashValue32("title_lodge")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cUIText* text = static_cast<cUIText*>(widget);
        switch (players->getLastHub(0)) {
        case 0x11:
        case 0x12:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak1"));
            break;
        case 0x13:
        case 0x14:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak2"));
            break;
        default:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak3"));
            break;
        }
    }
}
#endif
