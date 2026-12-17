#include "common.h"
#include "object/transformmodifier.h"
#include "object/modifierblock.h"
#include "object/movenode.h"
#include "bx/replayframe.h"
#include "bx/memman.h"
#include "object/splinemodifier.h"
#include "object/parentmodifier.h"
#include "object/rollermodifier.h"
#include "object/magnetmodifier.h"
#include "object/avasplinemodifier.h"
#include "object/physicsmodifier.h"
#include "object/effectmodifier.h"
#include "object/railmodifier.h"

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
    id.m_uiRID = 0xFFFFFFFF;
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
            static_cast<cRailModifier*>(link)->update();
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
void tModifierBlock::signal(int signal, float arg)
{
    if (RootTransform) {
        RootTransform->signal(signal, arg);
    }
    if (UVScroll) {
        UVScroll->signal(signal, arg);
    }
    if (TexFlip) {
        TexFlip->signal(signal, arg);
    }
    if (Physics) {
        Physics->signal(signal, arg);
    }
    cEffectLink* head = Effect.getNext();
    if (head) {
        cEffectLink* link = head;
        cEffectLink* next;
        do {
            next = link->getNext();
            static_cast<cEffectModifier*>(link)->signal(signal, arg);
            link = next;
        } while (link);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", applyForce__14tModifierBlockRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void tModifierBlock::applyForce(const tIntersectInfo& intInfo, const t4Vector& force)
{
    cMoveNode* parent = getParent();
    if (parent != 0) {
        parent->applyForce(intInfo, force);
    }
}
#endif

INCLUDE_ASM("object/modifierblock", updateIntersectInfo__14tModifierBlockR14tIntersectInfo);
#ifdef SKIP_ASM
void tModifierBlock::updateIntersectInfo(tIntersectInfo& intInfo)
{
    if (RootTransform != 0) {
        RootTransform->updateIntersectInfo(intInfo);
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
        if (static_cast<cRailModifier*>(link)->SplineId.m_uiRID == splineId.m_uiRID) {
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
    tModifierBlockReplay state;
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
        state.PhysicsType = Physics->getPhysicsType();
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
#ifdef SKIP_ASM
void tModifierBlock::readFromReplayFrame(cBxReplayFrame* data)
{
    tModifierBlockReplay state;
    RootTransform = 0;
    UVScroll = 0;
    TexFlip = 0;
    Physics = 0;
    data->read(reinterpret_cast<char*>(&state), sizeof(state));
    if (state.Flags & 1) {
        if (state.TransformType == 1) {
            RootTransform = new ("SplineModifier", 0x20000000, 0) cSplineModifier(data);
        } else if (state.TransformType == 2) {
            RootTransform = new ("SplineModifier", 0x20000000, 0) cMultiSplineModifier(data);
        } else if (state.TransformType == 4) {
            RootTransform = new ("ParentModifier", 0x20000000, 0) cParentModifier(data);
        } else if (state.TransformType == 3) {
            RootTransform = new ("PositionModifier", 0x20000000, 0) cPositionModifier(data);
        } else if (state.TransformType == 5) {
            RootTransform = new ("RollerModifier", 0x20000000, 0) cRollerModifier(data);
        } else if (state.TransformType == 6) {
            RootTransform = new ("MagnetModifier", 0x20000000, 0) cMagnetModifier(data);
        } else if (state.TransformType == 7) {
            RootTransform = new ("AvaSplineModifier", 0x20000000, 0) cAvaSplineModifier(data);
        }
    }
    if (state.Flags & 2) {
        UVScroll = new ("UVScrollModifier", 0x20000000, 0) cUVScrollModifier(data);
    }
    if (state.Flags & 4) {
        TexFlip = new ("TexFlipModifier", 0x20000000, 0) cTexFlipModifier(data);
    }
    if ((state.Flags & 8) && state.PhysicsType == 1) {
        Physics = new ("BoostModifier", 0x20000000, 0) cBoostModifier(data);
    }
    for (int i = 0; i < state.NumEffects; i++) {
        cEffectLink* effect;
        if (state.EffectTypes[i] == 1) {
            effect = new ("ParticleModifier", 0x20000000, 0) cParticleModifier(data);
        } else if (state.EffectTypes[i] == 2) {
            effect = new ("DynamicParticleModifier", 0x20000000, 0) cDynamicParticleModifier(data);
        } else if (state.EffectTypes[i] == 3) {
            effect = new ("HaloModifier", 0x20000000, 0) cHaloModifier(data);
        } else {
            effect = 0;
        }
        Effect.append(effect);
    }
    for (int i = 0; i < state.NumRails; i++) {
        Rail.append(new ("RailModifier", 0x20000000, 0) cRailModifier(data));
    }
}
#endif

INCLUDE_RODATA("object/modifierblock", D_0048E8D0);

INCLUDE_RODATA("object/modifierblock", D_0048E8E0);

INCLUDE_RODATA("object/modifierblock", D_0048E8F0);

INCLUDE_RODATA("object/modifierblock", D_0048E908);

INCLUDE_RODATA("object/modifierblock", D_0048E918);

INCLUDE_RODATA("object/modifierblock", D_0048E928);

INCLUDE_RODATA("object/modifierblock", D_0048E940);

INCLUDE_RODATA("object/modifierblock", D_0048E958);

INCLUDE_RODATA("object/modifierblock", D_0048E968);

INCLUDE_RODATA("object/modifierblock", D_0048E978);

INCLUDE_RODATA("object/modifierblock", D_0048E990);

INCLUDE_RODATA("object/modifierblock", D_0048E9A8);

INCLUDE_RODATA("object/modifierblock", D_0048E9B8);

