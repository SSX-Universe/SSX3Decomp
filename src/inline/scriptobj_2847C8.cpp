// Out-of-line copies of the inlines in scriptobj.h (see docs/decomp_workflow.md, "Inline copies").
// Out-of-line copies of the inlines in scripter/scriptobj.h (see src/inline/README.md).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "scriptobj.h"
#endif
#include "scripter/scriptobj.h"

INCLUDE_ASM("inline/scriptobj_2847C8", GetObjectType__13cScriptObject);

INCLUDE_ASM("inline/scriptobj_2847C8", GetObjectID__13cScriptObject);

INCLUDE_ASM("inline/scriptobj_2847C8", IsInUse__13cScriptObject);
