#include "common.h"
#include "ai/focusbox.h"

INCLUDE_ASM("ai/focusbox", purgesection__9cFocusManUi);
#ifdef SKIP_ASM
// Drops the focus instances that belong to a section being unloaded, compacting the list in place.
void cFocusMan::purgesection(unsigned int section)
{
    int kept = 0;
    for (int i = 0; i < NumFocusInstances; i++) {
        tInstanceRecord* instance = FocusInstances[i];
        if (instance->m_RID.m_Section != section) {
            FocusInstances[kept] = instance;
            kept++;
        }
    }
    NumFocusInstances = kept;
}
#endif

INCLUDE_ASM("ai/focusbox", reset__9cFocusMan);

INCLUDE_ASM("ai/focusbox", func_001033B0);

INCLUDE_ASM("ai/focusbox", func_001033F8);

INCLUDE_ASM("ai/focusbox", func_00103480);

INCLUDE_ASM("ai/focusbox", readFromReplayFrame__9cFocusManP15cReplayFramePtr);

