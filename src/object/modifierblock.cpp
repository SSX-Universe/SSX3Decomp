#include "common.h"
#include "object/modifierblock.h"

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

INCLUDE_ASM("object/modifierblock", func_00352AE8);

INCLUDE_ASM("object/modifierblock", func_00352B88);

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

INCLUDE_ASM("object/modifierblock", func_00352C70);

INCLUDE_ASM("object/modifierblock", func_00352D20);

INCLUDE_ASM("object/modifierblock", func_00352DD0);

INCLUDE_ASM("object/modifierblock", func_00352E50);

INCLUDE_ASM("object/modifierblock", func_00352E98);

INCLUDE_ASM("object/modifierblock", func_00352ED0);

INCLUDE_ASM("object/modifierblock", func_00352F08);

INCLUDE_ASM("object/modifierblock", func_00352F40);

INCLUDE_ASM("object/modifierblock", func_00353020);

INCLUDE_ASM("object/modifierblock", func_00353098);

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

INCLUDE_ASM("object/modifierblock", func_003531D0);

INCLUDE_ASM("object/modifierblock", func_00353228);

INCLUDE_ASM("object/modifierblock", func_00353278);

INCLUDE_ASM("object/modifierblock", func_00353300);

INCLUDE_ASM("object/modifierblock", func_00353398);

INCLUDE_ASM("object/modifierblock", func_00353418);

INCLUDE_ASM("object/modifierblock", func_00353448);

INCLUDE_ASM("object/modifierblock", tModifierBlock_readFromReplayFrame);

