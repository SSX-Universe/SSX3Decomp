// Out-of-line copies of the inlines in wscripttask.h (see src/inline/README.md). In retail they follow
// inline/wscriptprocess_30D390.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "wscripttask.h"
#endif
#include "wscript/wscripttask.h"

// Implicit destructor.
INCLUDE_ASM("inline/wscripttask_30D420", _$_12cWScriptTask);
#ifdef SKIP_ASM
cWScriptTask::~cWScriptTask()
{
}
#endif

INCLUDE_ASM("inline/wscripttask_30D420", getLocalTable__12cWScriptTask);

INCLUDE_ASM("inline/wscripttask_30D420", getTaskId__C12cWScriptTask);

INCLUDE_ASM("inline/wscripttask_30D420", abortTask__12cWScriptTask);

INCLUDE_ASM("inline/wscripttask_30D420", func_0030D478);
#ifdef SKIP_ASM
// Returns the word at +0x64 of its argument (a member getter; the class is not known).
extern "C" int func_0030D478(char* self)
{
    return *reinterpret_cast<int*>(self + 0x64);
}
#endif
