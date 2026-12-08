#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00284820", OnDataUnavailable__15cBXScriptEnginei);
#ifdef SKIP_ASM
// The base class has no data to fetch.
bool cBXScriptEngine::OnDataUnavailable(int scriptDataIndex)
{
    return false;
}
#endif
