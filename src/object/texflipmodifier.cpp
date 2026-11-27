#include "common.h"
#include "object/modifierblock.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "eamath.h"

INCLUDE_ASM("object/texflipmodifier", __16cTexFlipModifierRC15tAddTexFlipDataP15tInstanceRecord);
#ifdef SKIP_ASM
cTexFlipModifier::cTexFlipModifier(const tAddTexFlipData& data, tInstanceRecord* instance)
{
    Instance = instance;
    TexIndex = 0;
    NumMaterials = 0;
    NumTexFlipMaterials = 0;
    Type = data.Type;
    Speed = data.Speed * (1.0f / cAppMan::getAppMan()->getTimerHz());
    Dir = data.Dir;
    Time = 0.0f;
    BaseSpeed = Speed;
    if (data.StartId < Time) {
        TexIndex = static_cast<int>(EA::Math::fCeil(frand(8.0f)));
    } else {
        TexIndex = data.StartId;
    }
    setupTexFlip();
}
#endif

INCLUDE_ASM("object/texflipmodifier", func_0035F1A8);

INCLUDE_ASM("object/texflipmodifier", setupTexFlip__16cTexFlipModifier);

INCLUDE_ASM("object/texflipmodifier", setTexIndex__16cTexFlipModifieri);
#ifdef SKIP_ASM
// Picks a texture; an index past the end gives the last one.
void cTexFlipModifier::setTexIndex(int index)
{
    if (index >= getNumTextures()) {
        index = getNumTextures() - 1;
    }
    TexIndex = index;
    setupMaterialRecords();
}
#endif

INCLUDE_ASM("object/texflipmodifier", setupMaterialRecords__16cTexFlipModifier);
#ifdef SKIP_ASM
// Gives each animated material copy the current texture of its flip.
void cTexFlipModifier::setupMaterialRecords()
{
    for (int i = 0; i < NumMaterials; i++) {
        tMaterialBlockRecord* block = reinterpret_cast<tMaterialBlockRecord*>(Instance->m_MaterialBlock);
        tTextureFlipRecord* flip = block->m_Materials[i].m_pMaterial->m_TextureFlip.m_pTextureFlip;
        if (flip) {
            MaterialBlock.MaterialRecords[i].m_sTexture = flip->GetTextureTable()[TexIndex];
        }
    }
}
#endif

INCLUDE_ASM("object/texflipmodifier", update__16cTexFlipModifier);

INCLUDE_ASM("object/texflipmodifier", signal__16cTexFlipModifierif);
#ifdef SKIP_ASM
// The signal numbers have no names: 300 sets the speed, 301 picks a texture and 302 steps to the next one.
void cTexFlipModifier::signal(int signal, float value)
{
    switch (signal) {
    case 300:
        Speed = value;
        break;
    case 301:
        if (value >= 0.0f && value < 9.0f) {
            TexIndex = static_cast<int>(EA::Math::fCeil(value));
            setTexIndex(TexIndex);
        }
        break;
    case 302:
        TexIndex++;
        if (TexIndex >= getNumTextures()) {
            TexIndex = 1;
        }
        setTexIndex(TexIndex);
        break;
    }
}
#endif

