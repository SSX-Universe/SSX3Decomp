#include "common.h"
#include "object/effectmodifier.h"
#include "object/movenode.h"
#include "object/modifierblock.h"
#include "bx/memman.h"

INCLUDE_ASM("object/movenode", __9cMoveNodei12tObjNodeTypeP15tInstanceRecord);
#ifdef SKIP_ASM
cMoveNode::cMoveNode(const int id, tObjNodeType type, tInstanceRecord* instance)
    : cInstanceNode(id, type, instance)
{
    ModifierBlock = 0;
    Debounce = 0;
    Fade = 1.0f;
    TransferHack = false;
    setRootTransformDirty();
}
#endif

INCLUDE_ASM("object/movenode", cMoveNode_cMoveNode);

INCLUDE_ASM("object/movenode", func_003553C0);

INCLUDE_ASM("object/movenode", func_00355420);

INCLUDE_ASM("object/movenode", addModifierBlock__9cMoveNode);
#ifdef SKIP_ASM
void cMoveNode::addModifierBlock()
{
    ModifierBlock = new ("tModifierBlock", 0x20000000, 0) tModifierBlock;
}
#endif

INCLUDE_ASM("object/movenode", addTransformModifier__9cMoveNodeP18cTransformModifier);
#ifdef SKIP_ASM
// Swaps in a new root transform, with the overlap system taken down while it changes. The instance flag
// 0x20 is cleared and 0x40 set (their names aren't known yet).
void cMoveNode::addTransformModifier(cTransformModifier* modifier)
{
    restoreOverlapSystem();
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remTransformModifier();
    }
    ModifierBlock->RootTransform = modifier;
    setupOverlapSystem();
    Instance->m_iFlags = (Instance->m_iFlags & ~0x20u) | 0x40;
}
#endif

INCLUDE_ASM("object/movenode", addUVScrollModifier__9cMoveNodeP17cUVScrollModifier);
#ifdef SKIP_ASM
// A node has at most one: an existing one is removed first.
void cMoveNode::addUVScrollModifier(cUVScrollModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remUVScrollModifier();
    }
    ModifierBlock->UVScroll = modifier;
}
#endif

INCLUDE_ASM("object/movenode", addTexFlipModifier__9cMoveNodeP16cTexFlipModifier);
#ifdef SKIP_ASM
// A node has at most one: an existing one is removed first.
void cMoveNode::addTexFlipModifier(cTexFlipModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remTexFlipModifier();
    }
    ModifierBlock->TexFlip = modifier;
}
#endif

INCLUDE_ASM("object/movenode", addPhysicsModifier__9cMoveNodeP16cPhysicsModifier);
#ifdef SKIP_ASM
// A node has at most one: an existing one is removed first.
void cMoveNode::addPhysicsModifier(cPhysicsModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remPhysicsModifier();
    }
    ModifierBlock->Physics = modifier;
}
#endif

INCLUDE_ASM("object/movenode", addEffectModifier__9cMoveNodeP15cEffectModifier);
#ifdef SKIP_ASM
void cMoveNode::addEffectModifier(cEffectModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    }
    ModifierBlock->Effect.add(modifier);
}
#endif

INCLUDE_ASM("object/movenode", func_003556A8);

INCLUDE_ASM("object/movenode", func_003556F8);

INCLUDE_ASM("object/movenode", func_00355748);

INCLUDE_ASM("object/movenode", func_00355770);

INCLUDE_ASM("object/movenode", func_00355858);

INCLUDE_ASM("object/movenode", func_00355878);

INCLUDE_ASM("object/movenode", func_00355888);

INCLUDE_ASM("object/movenode", func_003558B8);

INCLUDE_ASM("object/movenode", func_00355918);

INCLUDE_ASM("object/movenode", func_00355978);

INCLUDE_ASM("object/movenode", func_003559F8);

INCLUDE_ASM("object/movenode", func_00355A78);

INCLUDE_ASM("object/movenode", func_00355AD0);

INCLUDE_ASM("object/movenode", cMoveNode_addSpline);

INCLUDE_ASM("object/movenode", func_00355B90);

INCLUDE_ASM("object/movenode", func_00355BF0);

INCLUDE_ASM("object/movenode", func_00355C50);

INCLUDE_ASM("object/movenode", addParticle__9cMoveNodeP16tAddParticleData);

INCLUDE_ASM("object/movenode", cMoveNode_addDynamicParticle);

INCLUDE_ASM("object/movenode", func_00355DB8);

INCLUDE_ASM("object/movenode", func_00355E38);

INCLUDE_ASM("object/movenode", cMoveNode_addHalo);

INCLUDE_ASM("object/movenode", transferFromOld__9cMoveNodeP13cInstanceNode);

INCLUDE_ASM("object/movenode", func_00356020);

INCLUDE_ASM("object/movenode", func_00356078);

INCLUDE_ASM("object/movenode", func_003560C0);

INCLUDE_ASM("object/movenode", func_00356128);

INCLUDE_ASM("object/movenode", func_00356198);

INCLUDE_ASM("object/movenode", func_00356298);

INCLUDE_ASM("object/movenode", func_00356608);

INCLUDE_ASM("object/movenode", cMoveNode_setupOverlapSystem);

INCLUDE_ASM("object/movenode", func_003567E0);

INCLUDE_ASM("object/movenode", func_003568B0);

INCLUDE_ASM("object/movenode", func_003569D0);

INCLUDE_ASM("object/movenode", func_00356A00);

INCLUDE_ASM("object/movenode", func_00356A28);

INCLUDE_ASM("object/movenode", func_00356A70);

INCLUDE_ASM("object/movenode", func_00356AB8);

INCLUDE_ASM("object/movenode", func_00356AE0);

INCLUDE_ASM("object/movenode", func_00356B08);

INCLUDE_ASM("object/movenode", func_00356B30);

INCLUDE_ASM("object/movenode", func_00356BF0);

INCLUDE_ASM("object/movenode", func_00356C48);

INCLUDE_ASM("object/movenode", func_00356CC8);

INCLUDE_ASM("object/movenode", func_00356D48);

INCLUDE_ASM("object/movenode", func_00356DB0);

INCLUDE_ASM("object/movenode", func_00356E60);

INCLUDE_ASM("object/movenode", func_00356E98);

INCLUDE_ASM("object/movenode", func_00356EB8);

INCLUDE_ASM("object/movenode", func_00356F10);

INCLUDE_ASM("object/movenode", func_00356F68);

INCLUDE_RODATA("object/movenode", D_0048E9D8);

INCLUDE_RODATA("object/movenode", D_0048E9E8);

INCLUDE_RODATA("object/movenode", D_0048EA00);

INCLUDE_RODATA("object/movenode", D_0048EA10);

INCLUDE_RODATA("object/movenode", D_0048EA20);

INCLUDE_RODATA("object/movenode", D_0048EA30);

INCLUDE_RODATA("object/movenode", D_0048EA40);

INCLUDE_RODATA("object/movenode", D_0048EA50);

INCLUDE_RODATA("object/movenode", D_0048EA60);

INCLUDE_RODATA("object/movenode", D_0048EA70);

INCLUDE_RODATA("object/movenode", D_0048EC28);

INCLUDE_RODATA("object/movenode", D_0048EDE0);

INCLUDE_RODATA("object/movenode", D_0048EE60);

INCLUDE_RODATA("object/movenode", D_0048F008);

INCLUDE_RODATA("object/movenode", D_0048F080);

INCLUDE_RODATA("object/movenode", D_0048F168);

INCLUDE_RODATA("object/movenode", D_0048F250);

INCLUDE_RODATA("object/movenode", D_0048F338);

INCLUDE_RODATA("object/movenode", D_0048F420);

INCLUDE_RODATA("object/movenode", D_0048F508);

INCLUDE_RODATA("object/movenode", D_0048F5F0);

