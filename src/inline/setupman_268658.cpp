// Out-of-line copies of the inlines in setupman.h (see docs/decomp_workflow.md, "Inline copies").
// The cSetupMan row and setting events' clones, with their vtables and inline destructors.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "setupman.h"
#endif
#include "online/setupman.h"

INCLUDE_ASM("inline/setupman_268658", _$_21tUnknownSetupRowEvent);

INCLUDE_ASM("inline/setupman_268658", clone__C21tUnknownSetupRowEvent);

INCLUDE_ASM("inline/setupman_268658", _$_25tUnknownSetupSettingEvent);

INCLUDE_ASM("inline/setupman_268658", clone__C25tUnknownSetupSettingEvent);
