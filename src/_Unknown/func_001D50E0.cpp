#include "common.h"
#include "fe/festaterelogin.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_001D50E0", onWidgetCreate__15cFEStateReloginP8cUIThing);
#ifdef SKIP_ASM
void cFEStateRelogin::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextReconnecting")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNReconnecting"));
    }
}
#endif
