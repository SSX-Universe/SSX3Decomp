#include "common.h"
#include "object/animdelta.h"
#include "wscript/wscriptargs.h"

INCLUDE_ASM("_Unknown/func_00359228", __14cAnimDeltaNodeiP15tInstanceRecordPC18tMakeAnimDeltaData);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(const int id, tInstanceRecord* instance, const tMakeAnimDeltaData* data)
    : cAnimObjectNode(id, ATYPE_ANIMDELTA, instance, reinterpret_cast<const tMakeAnimObjectData*>(data))
{
    Delta = 0.0f;
    AnimActive = false;
}
#endif
