#include "common.h"
#include "object/instancenode.h"
#include "object/particlenode.h"
#include "object/meshanimnode.h"
#include "object/debouncenode.h"
#include "wscript/wscriptman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/checkActiveNode", checkActiveNode__FP13cInstanceNodeiPv);
#ifdef SKIP_ASM
int checkActiveNode(cInstanceNode* node, int type, void* data)
{
    if (node->isType(ATYPE_FENCE)) {
        return 1;
    }
    if (node->isType(ATYPE_DEAD)) {
        return 1;
    }
    if (node->isType(ATYPE_DEADFADE)) {
        return 1;
    }
    if (node->isType(type)) {
        node->makeActive();
        return 1;
    }

    tInstanceRecord* instance = node->Instance;
    switch (type) {
    case ATYPE_PARTICLE:
        instance->m_pActiveNode = 0;
        new ("cParticleNode", 0x20000000, 0)
            cParticleNode(1, instance, static_cast<tMakeParticleData*>(data), node);
        return -1;
    case ATYPE_MESHANIM:
        instance->m_pActiveNode = 0;
        new ("cMeshAnim", 0x20000000, 0) cMeshAnimNode(1, instance, static_cast<tMakeMeshAnimData*>(data),
                                                       cWScriptMan::TheWScriptMan->CollideInfo, node);
        return -1;
    case ATYPE_DEBOUNCE:
        instance->m_pActiveNode = 0;
        new ("cDebounce", 0x20000000, 0)
            cDebounceNode(1, instance, static_cast<tMakeDebounceData*>(data), node);
        return -1;
    case ATYPE_DEADFADE:
        instance->m_pActiveNode = 0;
        new ("cDeadFade", 0x20000000, 0)
            cDeadFadeNode(1, instance, static_cast<tMakeDeadFadeData*>(data), node);
        return -1;
    default:
        delete node;
        return 0;
    }
}
#endif
