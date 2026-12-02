#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/particlenode.h"
#include "object/splinemodifier.h"
#include "object/modifierblock.h"
#include "object/physicsmodifier.h"
#include "scripter/ssxscriptengine.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/player.h"
#include "bx/memman.h"

// The script functions that give a moving instance a particle effect, a position, a parent or child, a spline,
// a texture scroll or flip, or a boost (PSP names and file order: they follow AddRollerFunc). The PSP build stubs
// out MakeParticleFunc and AddParticleFunc.

// Whether a particle effect at pos is worth making (no source name; see docs/unnamed_symbols.md): always while a
// NIS plays (the PSP's cSSXScriptEngine::IsNISActive), otherwise only within 300 m of a player or mission rider.
static inline bool func_unknownParticleInRange(const t4Vector& pos)
{
    bool nisActive = ScriptEngine->mPlayingNISList != keNISList_Num; // cSSXScriptEngine::IsNISActive
    if (nisActive) {
        return true;
    }
    int count = SSXApp->getGame()->getAI()->NumberOfPlayersAllocated;
    for (int i = 0; i < count; i++) {
        if (~(pos - SSXApp->getGame()->getAI()->Players[i]->getPosition()) < 30000.0f) {
            return true;
        }
    }
    count = SSXApp->getGame()->getAI()->NumberOfMissionRidersLoaded;
    for (int i = 0; i < count; i++) {
        if (~(pos - SSXApp->getGame()->getAI()->MissionRiders[i]->getPosition()) < 30000.0f) {
            return true;
        }
    }
    return false;
}

INCLUDE_ASM("viewer/viewer", MakeParticleFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Makes the instance a particle emitter. The node keeps the data, so it is allocated.
luno::cLunoVar MakeParticleFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeParticleData sDefaults = tMakeParticleData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarInt,
        luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarInt,
        luno::kLunoVarNil};
    tMakeParticleData* params = new ("MakeParticleData", 0x20000000, 0) tMakeParticleData;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        delete params;
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0) {
        int result = checkActiveNode(inst->m_pActiveNode, ATYPE_PARTICLE, params);
        if (result != 0) {
            if (result > 0) {
                delete params;
            }
            return D_004C9098;
        }
    }
    if (params->LifeR > params->Life) {
        params->LifeR = params->Life;
    }
    new ("ParticleNode", 0x20000000, 0) cParticleNode(1, inst, params, 0);
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddRiderPositionFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Puts a moving instance at a rider, offset in the rider's frame.
luno::cLunoVar AddRiderPositionFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddRiderPositionData sDefaults = tAddRiderPositionData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarFloat,
                                                luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarNil};
    tAddRiderPositionData data;
    tAddRiderPositionData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
    if (node != 0 && node->isMoveNode() && params->Being != -1) {
        t4Vector position =
            static_cast<cBeing*>(SSXApp->getGame()->getAI()->Riders[params->Being])->getPosition();
        position += static_cast<cBeing*>(SSXApp->getGame()->getAI()->Riders[params->Being])->getTransform() *
                    t4Vector(params->OffsetX, params->OffsetY, params->OffsetZ, 0.0f);
        node->addPosition(position);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddParentFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Attaches a moving instance to a mesh of another (living) instance.
luno::cLunoVar AddParentFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddParentData sDefaults = tAddParentData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarInt,
                                                luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat};
    tAddParentData data;
    tAddParentData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (params->ParentId != tResourceID::Invalid()) {
        tInstanceRecord* parent = cWorld::getTheWorld()->getInstanceResource(params->ParentId);
        cInstanceNode* parentNode = parent != 0 ? parent->m_pActiveNode : 0;
        if (parentNode != 0 && !parentNode->isType(ATYPE_DEAD)) {
            cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
            if (node != 0 && node->isMoveNode()) {
                tInstanceRecord* parentInst = parentNode->Instance;
                node->addParent(parentInst, params->Mesh,
                                t4Vector(params->OffsetX, params->OffsetY, params->OffsetZ, 0.0f));
            }
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddChildFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Attaches another moving instance to a mesh of this (living) one.
luno::cLunoVar AddChildFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddChildData sDefaults = tAddChildData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarInt,
                                                luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat};
    tAddChildData data;
    tAddChildData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (params->ChildId != tResourceID::Invalid()) {
        cInstanceNode* parentNode = inst->m_pActiveNode;
        if (parentNode != 0 && !parentNode->isType(ATYPE_DEAD)) {
            tInstanceRecord* child = cWorld::getTheWorld()->getInstanceResource(params->ChildId);
            cMoveNode* node = static_cast<cMoveNode*>(child != 0 ? child->m_pActiveNode : 0);
            if (node != 0 && node->isMoveNode()) {
                tInstanceRecord* parentInst = parentNode->Instance;
                node->addParent(parentInst, params->Mesh,
                                t4Vector(params->OffsetX, params->OffsetY, params->OffsetZ, 0.0f));
            }
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddSplineFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Moves a moving instance along a spline.
luno::cLunoVar AddSplineFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddSplineData sDefaults = tAddSplineData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarInt,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarNil};
    tAddSplineData data;
    tAddSplineData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (params->SplineId != tResourceID::Invalid()) {
        cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
        if (node != 0 && node->isMoveNode()) {
            node->addSpline(*params);
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddMultiSplineFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Moves copies of a moving instance's model along a spline.
luno::cLunoVar AddMultiSplineFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddMultiSplineData sDefaults = tAddMultiSplineData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarInt,   luno::kLunoVarInt};
    tAddMultiSplineData data;
    tAddMultiSplineData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (params->SplineId != tResourceID::Invalid()) {
        cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
        if (node != 0 && node->isMoveNode()) {
            node->addSpline(*params);
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddUVScrollFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Scrolls a moving instance's texture.
luno::cLunoVar AddUVScrollFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddUVScrollData sDefaults = tAddUVScrollData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat};
    tAddUVScrollData data;
    tAddUVScrollData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
    if (node != 0 && node->isMoveNode()) {
        node->addUVScroll(*params);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddTexFlipFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Flips through a moving instance's textures.
luno::cLunoVar AddTexFlipFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddTexFlipData sDefaults = tAddTexFlipData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt,   luno::kLunoVarInt,
                                                luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarNil};
    tAddTexFlipData data;
    tAddTexFlipData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
    if (node != 0 && node->isMoveNode()) {
        node->addTexFlip(*params);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddBoostFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Makes a moving instance a boost pad.
luno::cLunoVar AddBoostFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddBoostData sDefaults = tAddBoostData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarFloat,
                                                luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
                                                luno::kLunoVarFloat, luno::kLunoVarFloat};
    tAddBoostData data;
    tAddBoostData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
    if (node != 0 && node->isMoveNode()) {
        node->addBoost(*params);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("viewer/viewer", AddParticleFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance a particle effect when it is near enough to be seen (a moving instance gets a particle
// modifier, a still one a particle node). The effect keeps the data, so it is allocated.
luno::cLunoVar AddParticleFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddParticleData sDefaults = tAddParticleData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt,   luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarInt,
        luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarInt,   luno::kLunoVarFloat, luno::kLunoVarInt,
        luno::kLunoVarNil};
    tAddParticleData* params = new ("AddParticleData", 0x20000000, 0) tAddParticleData;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->LifeR > params->Life) {
        params->LifeR = params->Life;
    }
    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
    if (node != 0) {
        if (node->isMoveNode()) {
            t4Vector position = node->getRootTransform()->getOffset();
            if (func_unknownParticleInRange(position)) {
                node->addParticle(params);
                return D_004C9098;
            }
        }
    } else {
        t4Vector position = inst->m_fmTransform.getOffset();
        if (func_unknownParticleInRange(position)) {
            new ("ParticleNode", 0x20000000, 0) cParticleNode(1, inst, static_cast<tMakeParticleData*>(params), 0);
            return D_004C9098;
        }
    }
    delete params;
    return D_004C9098;
}
#endif

INCLUDE_RODATA("viewer/viewer", D_00489718);

INCLUDE_RODATA("viewer/viewer", D_00489730);

INCLUDE_RODATA("viewer/viewer", D_00489740);
