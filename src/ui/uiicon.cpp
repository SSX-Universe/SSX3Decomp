#include "common.h"
#include "ui/uiicon.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include "ui/uiengine.h"

INCLUDE_ASM("ui/uiicon", setUIData__7cUIIconP13tUIBaseObject);

INCLUDE_ASM("ui/uiicon", func_00398A60__FRfT0);
#ifdef SKIP_ASM
// Swaps two floats.
void func_00398A60(float& a, float& b)
{
    float t = a;
    a = b;
    b = t;
}
#endif

INCLUDE_ASM("ui/uiicon", render2D__7cUIIconff);

INCLUDE_ASM("ui/uiicon", setTextureByHashValue__7cUIIconi);
#ifdef SKIP_ASM
// Points the icon at the texture with the given name hash in the engine's texture bank.
void cUIIcon::setTextureByHashValue(int hashValue)
{
    mpTextureElem = mpScreen->mpState->mpEngine->mTextureBank.getElementByHashname(hashValue);
}
#endif
