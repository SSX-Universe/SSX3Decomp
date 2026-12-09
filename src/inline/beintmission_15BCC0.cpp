// Out-of-line copies of the inlines in beintmission.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintmission.h"
#endif
#include "be/beintmission.h"

INCLUDE_ASM("inline/beintmission_15BCC0", submit__19cBEMissionInterface);

INCLUDE_ASM("inline/beintmission_15BCC0", discard__19cBEMissionInterface);

INCLUDE_ASM("inline/beintmission_15BCC0", purgeInterface__19cBEMissionInterface);

INCLUDE_ASM("inline/beintmission_15BCC0", getNextSessionID__C19cBEMissionInterface);
// The inline accessor's out-of-line copy (#pragma implementation of be/beintmission.h).

INCLUDE_ASM("inline/beintmission_15BCC0", setNextSessionID__19cBEMissionInterfaceUi);
// The inline accessor's out-of-line copy (#pragma implementation of be/beintmission.h).

INCLUDE_ASM("inline/beintmission_15BCC0", setMissionActive__19cBEMissionInterfaceb);

// The default constructor, an out-of-line copy (#pragma implementation).
INCLUDE_ASM("inline/beintmission_15BCC0", __19cBEMissionInterface);
