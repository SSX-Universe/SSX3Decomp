#include "common.h"
#include "object/transformmodifier.h"
#include "object/modifierblock.h"
#include "object/movenode.h"
#include "bx/replayframe.h"

INCLUDE_ASM("object/modifierblock", __14tModifierBlock);
#ifdef SKIP_ASM
tModifierBlock::tModifierBlock()
{
    Effect.Next = 0;
    Effect.Prev = 0;
    Rail.Next = 0;
    Rail.Prev = 0;
    RootTransform = 0;
    UVScroll = 0;
    TexFlip = 0;
    Physics = 0;
}
#endif

INCLUDE_ASM("object/modifierblock", _$_14tModifierBlock);
#ifdef SKIP_ASM
tModifierBlock::~tModifierBlock()
{
    remTransformModifier();
    remUVScrollModifier();
    remTexFlipModifier();
    remPhysicsModifier();
    remEffectModifier();
    tResourceID id;
    id.m_ID = 0xFFFFFFFF;
    remRailModifier(id);
}
#endif

INCLUDE_ASM("object/modifierblock", getBoundBox__C14tModifierBlock);
#ifdef SKIP_ASM
const tBoundBox* tModifierBlock::getBoundBox() const
{
    if (RootTransform) {
        return RootTransform->getBoundBox();
    }
    return 0;
}
#endif

INCLUDE_ASM("object/modifierblock", setBoundBox__14tModifierBlockRC9tBoundBox);
#ifdef SKIP_ASM
void tModifierBlock::setBoundBox(const tBoundBox& boundbox)
{
    if (RootTransform != 0) {
        RootTransform->setBoundBox(boundbox);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", getRadius__C14tModifierBlock);
#ifdef SKIP_ASM
float tModifierBlock::getRadius() const
{
    if (RootTransform != 0) {
        return RootTransform->getRadius();
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("object/modifierblock", setRadius__14tModifierBlockf);
#ifdef SKIP_ASM
void tModifierBlock::setRadius(float radius)
{
    if (RootTransform != 0) {
        RootTransform->setRadius(radius);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", preUpdate__14tModifierBlock);
#ifdef SKIP_ASM
// Updates each modifier; a physics modifier that is no longer active is removed.
void tModifierBlock::preUpdate()
{
    if (RootTransform) {
        RootTransform->update();
    }
    if (UVScroll) {
        UVScroll->update();
    }
    if (TexFlip) {
        TexFlip->update();
    }
    if (Physics) {
        Physics->update();
        if (!Physics->isActive()) {
            remPhysicsModifier();
        }
    }
}
#endif

INCLUDE_ASM("object/modifierblock", postUpdate__14tModifierBlock);
#ifdef SKIP_ASM
// Updates the effects and rails (each may unlink itself), then the root transform modifier's post-update.
void tModifierBlock::postUpdate()
{
    if (Effect.getNext()) {
        cEffectLink* next;
        for (cEffectLink* link = Effect.getNext(); link; link = next) {
            next = link->getNext();
            static_cast<cEffectModifier*>(link)->update();
        }
    }
    if (Rail.Next) {
        cRailLink* next;
        for (cRailLink* link = Rail.Next; link; link = next) {
            next = link->Next;
            link->update();
        }
    }
    if (RootTransform) {
        RootTransform->postUpdate();
    }
}
#endif

INCLUDE_ASM("object/modifierblock", render__14tModifierBlock);
#ifdef SKIP_ASM
// Renders the effects (each may unlink itself) and then the root transform modifier.
void tModifierBlock::render()
{
    if (Effect.getNext()) {
        cEffectLink* next;
        for (cEffectLink* link = Effect.getNext(); link; link = next) {
            next = link->getNext();
            static_cast<cEffectModifier*>(link)->render();
        }
    }
    if (RootTransform) {
        RootTransform->render();
    }
}
#endif

INCLUDE_ASM("object/modifierblock", isRootTransformDirty__C14tModifierBlock);
#ifdef SKIP_ASM
bool tModifierBlock::isRootTransformDirty() const
{
    if (RootTransform && RootTransform->isRootTransformDirty()) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("object/modifierblock", updateRootTransform__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::updateRootTransform()
{
    if (RootTransform) {
        RootTransform->updateRootTransform();
    }
}
#endif

INCLUDE_ASM("object/modifierblock", isComplete__14tModifierBlock);
#ifdef SKIP_ASM
bool tModifierBlock::isComplete()
{
    if (RootTransform) {
        return RootTransform->isComplete();
    }
    return false;
}
#endif

INCLUDE_ASM("object/modifierblock", clearComplete__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::clearComplete()
{
    if (RootTransform != 0) {
        RootTransform->clearComplete();
    }
}
#endif

INCLUDE_ASM("object/modifierblock", signal__14tModifierBlockif);
#ifdef SKIP_ASM
// Passes the signal to every modifier; the next effect is read first in case one unlinks itself.
void tModifierBlock::signal(int signal, float value)
{
    if (RootTransform) {
        RootTransform->signal(signal, value);
    }
    if (UVScroll) {
        UVScroll->signal(signal, value);
    }
    if (TexFlip) {
        TexFlip->signal(signal, value);
    }
    if (Physics) {
        Physics->signal(signal, value);
    }
    cEffectLink* head = Effect.getNext();
    if (head) {
        cEffectLink* link = head;
        cEffectLink* next;
        do {
            next = link->getNext();
            static_cast<cEffectModifier*>(link)->signal(signal, value);
            link = next;
        } while (link);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", applyForce__14tModifierBlockRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void tModifierBlock::applyForce(const tIntersectInfo& info, const t4Vector& force)
{
    cMoveNode* parent = getParent();
    if (parent != 0) {
        parent->applyForce(info, force);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", updateIntersectInfo__14tModifierBlockR14tIntersectInfo);
#ifdef SKIP_ASM
void tModifierBlock::updateIntersectInfo(tIntersectInfo& info)
{
    if (RootTransform != 0) {
        RootTransform->updateIntersectInfo(info);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remTransformModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::remTransformModifier()
{
    if (RootTransform != 0) {
        delete RootTransform;
        RootTransform = 0;
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remUVScrollModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::remUVScrollModifier()
{
    if (UVScroll != 0) {
        delete UVScroll;
        UVScroll = 0;
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remTexFlipModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::remTexFlipModifier()
{
    if (TexFlip != 0) {
        delete TexFlip;
        TexFlip = 0;
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remPhysicsModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::remPhysicsModifier()
{
    if (Physics != 0) {
        delete Physics;
        Physics = 0;
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remEffectModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::remEffectModifier()
{
    if (Effect.Next != 0) {
        cEffectLink* link = Effect.Next;
        while (link != 0) {
            cEffectLink* next = link->getNext();
            delete link;
            link = next;
        }
    }
}
#endif

INCLUDE_ASM("object/modifierblock", fadeEffectModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::fadeEffectModifier()
{
    if (Effect.Next != 0) {
        cEffectLink* link = Effect.Next;
        while (link != 0) {
            cEffectLink* next = link->getNext();
            link->fadeEffect();
            link = next;
        }
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remHaloModifier__14tModifierBlock);
#ifdef SKIP_ASM
void tModifierBlock::remHaloModifier()
{
    if (Effect.getNext()) {
        cEffectLink* link = Effect.getNext();
        while (link) {
            cEffectLink* next = link->getNext();
            if (link->getType() == 3) { // cHaloModifier::getType()
                delete link;
            }
            link = next;
        }
    }
}
#endif

INCLUDE_ASM("object/modifierblock", remRailModifier__14tModifierBlockG11tResourceID);
#ifdef SKIP_ASM
// Deletes the rail attached to splineId, or every rail when splineId is invalid.
void tModifierBlock::remRailModifier(tResourceID splineId)
{
    if (Rail.Next) {
        cRailLink* link = Rail.Next;
        if (splineId != tResourceID::Invalid()) {
            for (; link; link = link->Next) {
                if (static_cast<cRailModifier*>(link)->SplineId == splineId) {
                    delete link;
                    break;
                }
            }
        } else {
            while (link) {
                cRailLink* next = link->Next;
                delete link;
                link = next;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/modifierblock", transferEffectModifier__14tModifierBlockR11cEffectLink);
#ifdef SKIP_ASM
// Moves every effect on the other list onto this block, fading each one, and empties the list head.
void tModifierBlock::transferEffectModifier(cEffectLink& effect)
{
    cEffectLink* link = effect.getNext();
    while (link) {
        cEffectLink* next = link->getNext();
        link->fadeEffect();
        Effect.append(link);
        link = next;
    }
    effect.clear();
}
#endif

INCLUDE_ASM("object/modifierblock", findRail__14tModifierBlockG11tResourceID);
#ifdef SKIP_ASM
bool tModifierBlock::findRail(tResourceID splineId)
{
    for (cRailLink* link = Rail.Next; link; link = link->Next) {
        if (static_cast<cRailModifier*>(link)->SplineId.m_ID == splineId.m_ID) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("object/modifierblock", writeToReplayFrame__14tModifierBlockP14cBxReplayFrame);
#ifdef SKIP_ASM
void tModifierBlock::writeToReplayFrame(cBxReplayFrame* data)
{
    tUnknownModifierBlockReplay state;
    state.Flags = 0;
    state.PhysicsType = 0;
    state.TransformType = 0;
    state.NumEffects = 0;
    state.NumRails = 0;
    for (int i = 0; i < 32; i++) {
        state.EffectTypes[i] = 0;
    }
    if (RootTransform != 0) {
        state.Flags |= 1;
        state.TransformType = RootTransform->getTransformType();
    }
    if (UVScroll != 0) {
        state.Flags |= 2;
    }
    if (TexFlip != 0) {
        state.Flags |= 4;
    }
    if (Physics != 0) {
        state.Flags |= 8;
        state.PhysicsType = Physics->getType();
    }
    for (cEffectLink* effect = Effect.getNext(); effect != 0; effect = effect->getNext()) {
        state.EffectTypes[state.NumEffects++] = effect->getType();
    }
    if (state.NumEffects > 0) {
        state.Flags |= 0x10;
    }
    for (cRailLink* rail = Rail.Next; rail != 0; rail = rail->Next) {
        state.NumRails++;
    }
    if (state.NumRails > 0) {
        state.Flags |= 0x20;
    }
    data->write(reinterpret_cast<const char*>(&state), sizeof(state));
    if (RootTransform != 0) {
        RootTransform->writeToReplayFrame(data);
    }
    if (UVScroll != 0) {
        UVScroll->writeToReplayFrame(data);
    }
    if (TexFlip != 0) {
        TexFlip->writeToReplayFrame(data);
    }
    if (Physics != 0) {
        Physics->writeToReplayFrame(data);
    }
    if (state.NumEffects > 0) {
        for (cEffectLink* effect = Effect.getNext(); effect != 0; effect = effect->getNext()) {
            effect->writeToReplayFrame(data);
        }
    }
    if (state.NumRails > 0) {
        for (cRailLink* rail = Rail.Next; rail != 0; rail = rail->Next) {
            rail->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("object/modifierblock", readFromReplayFrame__14tModifierBlockP14cBxReplayFrame);

