// Out-of-line copies of the inlines in wscriptprocess.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/wscriptman_30D260.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "wscriptprocess.h"
#endif
#include "wscript/wscriptprocess.h"

// Out-of-line copies of the inlines in wscript/wscriptprocess.h (#pragma implementation).
INCLUDE_ASM("inline/wscriptprocess_30D390", isProcessEvent__15cWScriptProcessi);

INCLUDE_ASM("inline/wscriptprocess_30D390", clearState__15cWScriptProcess);

INCLUDE_ASM("inline/wscriptprocess_30D390", getNext__C15cWScriptProcess);

INCLUDE_ASM("inline/wscriptprocess_30D390", setNext__15cWScriptProcessP15cWScriptProcess);

INCLUDE_ASM("inline/wscriptprocess_30D390", getSectionId__15cWScriptProcess);

INCLUDE_ASM("inline/wscriptprocess_30D390", setTrickDef__15cWScriptProcessPC13tTrickNameDef);

INCLUDE_ASM("inline/wscriptprocess_30D390", getLocalTable__C15cWScriptProcess);

INCLUDE_ASM("inline/wscriptprocess_30D390", getProcessId__C15cWScriptProcess);

INCLUDE_ASM("inline/wscriptprocess_30D390", isMission__C15cWScriptProcess);

// Out-of-line copy of the wscriptprocess.h inline cWScriptProcess::runScriptCode(cWScriptProcess*, const char*). In
// retail it follows inline/wscriptprocess_30D390.
#ifdef SKIP_ASM
#pragma implementation "wscriptprocess.h"
#endif

INCLUDE_ASM("inline/wscriptprocess_30D390", runScriptCode__15cWScriptProcessP15cWScriptProcessPCc);

// Out-of-line copy of the wscriptprocess.h inline cWScriptProcess::runScriptCode(cWScriptTask*, const char*). In
// retail it follows inline/wscriptprocess_30D390.
#ifdef SKIP_ASM
#pragma implementation "wscriptprocess.h"
#endif

INCLUDE_ASM("inline/wscriptprocess_30D390", runScriptCode__15cWScriptProcessP12cWScriptTaskPCc);
