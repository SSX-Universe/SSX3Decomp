#include "common.h"
#include "fe/ovstates.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES_onWidgetCreate", onWidgetCreate__17cOVState_TOPTIMESP8cUIThing);
#ifdef SKIP_ASM
// The continue button reads "Continue" or "Return" by the overlay manager's misc data; the save-records
// button gets misc data 1.
void cOVState_TOPTIMES::onWidgetCreate(cUIThing* thing)
{
    unsigned int name = thing->getHashName();
    if (name == GetHashValue32("continue")) {
        cUIText* text = static_cast<cUIText*>(thing);
        if (cOVStateManager::mMiscData == 0) {
            text->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNReturn"));
        }
        thing->setMiscData(0);
    } else if (name == GetHashValue32("saverecords")) {
        thing->setMiscData(1);
    }
}
#endif
