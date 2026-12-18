// Out-of-line copies of the inlines in fememcard.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fememcard.h"
#endif
#include "fe/fememcard.h"

INCLUDE_ASM("inline/fememcard_1DDD28", isSavePressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", isLoadPressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", isDeletePressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", isCancelPressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", isOWPressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", isDeviceSelected__10cFEMemCard);

#ifndef VERSION_EU200 // v2.00 has these two copies in fe/fememcard, before updateSkip
INCLUDE_ASM("inline/fememcard_1DDD28", isNextMCPressed__10cFEMemCard);
#endif

#ifndef VERSION_EU200 // v2.00 has these two copies in fe/fememcard, before updateSkip
INCLUDE_ASM("inline/fememcard_1DDD28", isPrevMCPressed__10cFEMemCard);
#endif

INCLUDE_ASM("inline/fememcard_1DDD28", isFormatPressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", callbackIsRetryPressed__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", isActive__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", onCreateScreen__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", onMenuGainFocus__10cFEMemCardP8cUIGroup);

INCLUDE_ASM("inline/fememcard_1DDD28", onWidgetEvent__10cFEMemCardP8cUIThingUi);

INCLUDE_ASM("inline/fememcard_1DDD28", displayStatus__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", updateDone__10cFEMemCard);

INCLUDE_ASM("inline/fememcard_1DDD28", hideActionButtons__10cFEMemCardb);

INCLUDE_ASM("inline/fememcard_1DDD28", hideDeleteButton__10cFEMemCardb);

INCLUDE_ASM("inline/fememcard_1DDD28", hideMainButton__10cFEMemCardbT1);

INCLUDE_ASM("inline/fememcard_1DDD28", __10cFEMemCard);
