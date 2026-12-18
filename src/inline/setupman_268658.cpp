// Out-of-line copies of the inlines in setupman.h (see docs/decomp_workflow.md, "Inline copies").
// The cSetupMan row and setting events' clones, with their vtables and inline destructors.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "setupman.h"
#include "online/eventinline.h"
#endif
#include "online/setupman.h"
#ifdef SKIP_ASM
#include "online/setupmaninline.h"
#endif

INCLUDE_ASM("inline/setupman_268658", _$_14tSetupRowEvent);

INCLUDE_ASM("inline/setupman_268658", clone__C14tSetupRowEvent);

INCLUDE_ASM("inline/setupman_268658", _$_18tSetupSettingEvent);

INCLUDE_ASM("inline/setupman_268658", clone__C18tSetupSettingEvent);
