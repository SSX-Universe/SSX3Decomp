#include "common.h"
#include "ui/uiengine.h"
#include "ui/uitext.h"

INCLUDE_ASM("ui/uiengine", UIAsciiToUnicode__FPUsPCc);
#ifdef SKIP_ASM
// Widens a NUL-terminated byte string to 16-bit characters (bytes are sign-extended).
void UIAsciiToUnicode(unsigned short* dest, const char* src)
{
    for (; *src != 0; src++, dest++) {
        *dest = *src;
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("ui/uiengine", func_00397B08);

INCLUDE_ASM("ui/uiengine", func_00397B70);

INCLUDE_ASM("ui/uiengine", cUIEngine_loadFile);

INCLUDE_ASM("ui/uiengine", addScreenByHashName__9cUIEngineP8cUIStateUiP9cUIScreen);

INCLUDE_ASM("ui/uiengine", func_00397DF8);

INCLUDE_ASM("ui/uiengine", func_00398018);

INCLUDE_ASM("ui/uiengine", func_00398038);

INCLUDE_ASM("ui/uiengine", func_00398078);

INCLUDE_ASM("ui/uiengine", cUITextureBank_setData);

INCLUDE_ASM("ui/uiengine", getElementByHashname__14cUITextureBankUi);
#ifdef SKIP_ASM
cTextureElement* cUITextureBank::getElementByHashname(unsigned int hash)
{
    for (int i = 0; i < mNumElements; i++)
    {
        if (mpElements[i].mHashID == hash)
        {
            return &mpElements[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiengine", func_003983B8);

INCLUDE_ASM("ui/uiengine", func_003983F0);

INCLUDE_ASM("ui/uiengine", func_00398438);

INCLUDE_ASM("ui/uiengine", func_003984B0);

INCLUDE_RODATA("ui/uiengine", D_00493D80);

INCLUDE_RODATA("ui/uiengine", D_00493D90);

INCLUDE_RODATA("ui/uiengine", D_00493DA0);

INCLUDE_RODATA("ui/uiengine", D_00493DB0);

