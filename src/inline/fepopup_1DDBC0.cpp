// Out-of-line copies of the inlines in fepopup.h (see docs/decomp_workflow.md, "Inline copies"), with
// cUIStateBuyPopup's default constructor and destructor between them. In retail they follow _Unknown/cPopupInfo.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fepopup.h"
#endif
#include "fe/fepopup.h"

INCLUDE_ASM("inline/fepopup_1DDBC0", setDeferEventsFlag__10cPopupInfob);

INCLUDE_ASM("inline/fepopup_1DDBC0", getDeferEventsFlag__10cPopupInfo);

INCLUDE_ASM("inline/fepopup_1DDBC0", __12cScreenPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", getPopupInfo__12cScreenPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", setPassUpdate__12cScreenPopupb);

INCLUDE_ASM("inline/fepopup_1DDBC0", getPassUpdate__12cScreenPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", getEntryBoxText__12cScreenPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", isShowing__12cScreenPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", __16cUIStateBuyPopup);
#ifdef SKIP_ASM
cUIStateBuyPopup::cUIStateBuyPopup() : cFEState(0, 0)
{
}
#endif

INCLUDE_ASM("inline/fepopup_1DDBC0", _$_16cUIStateBuyPopup);
#ifdef SKIP_ASM
cUIStateBuyPopup::~cUIStateBuyPopup()
{
}
#endif

INCLUDE_ASM("inline/fepopup_1DDBC0", getPopupInfo__16cUIStateBuyPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", isAccept__16cUIStateBuyPopup);

INCLUDE_ASM("inline/fepopup_1DDBC0", initBuySongByCredit__16cUIStateBuyPopupPCci);

INCLUDE_ASM("inline/fepopup_1DDBC0", initBuySong__16cUIStateBuyPopupPCcii);

INCLUDE_ASM("inline/fepopup_1DDBC0", initBuyReward__16cUIStateBuyPopupiPCcii);
