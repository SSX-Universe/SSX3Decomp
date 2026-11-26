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

INCLUDE_ASM("ui/uiengine", __9cUIEngine);

INCLUDE_ASM("ui/uiengine", func_00397B70);

INCLUDE_ASM("ui/uiengine", loadFile__9cUIEnginePCc);

INCLUDE_ASM("ui/uiengine", addScreenByHashName__9cUIEngineP8cUIStateUiP9cUIScreen);

INCLUDE_ASM("ui/uiengine", render2D__9cUIEngine);

INCLUDE_ASM("ui/uiengine", func_00398018);

INCLUDE_ASM("ui/uiengine", update__9cUIEngine);

INCLUDE_ASM("ui/uiengine", func_00398078);

INCLUDE_ASM("ui/uiengine", setData__14cUITextureBankPCcPc);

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

INCLUDE_ASM("ui/uiengine", getFontByHashName__16cUIFontInterfaceUi);
#ifdef SKIP_ASM
cFont* cUIFontInterface::getFontByHashName(unsigned int hashName)
{
    for (char i = 0; i < mFontCount; i++) {
        if (mFontEntry[i].getHashName() == hashName) {
            return mFontEntry[i].getFont();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiengine", purgeFonts__16cUIFontInterface);

INCLUDE_ASM("ui/uiengine", addFontEntry__16cUIFontInterfaceiPcUi);
#ifdef SKIP_ASM
void cUIFontInterface::addFontEntry(int index, char* pFileName, unsigned int hashName)
{
    if (mFontCount < 4) {
        mFontEntry[index].setFileName(pFileName);
        mFontEntry[index].setHashName(hashName);
        mFontCount++;
    }
}
#endif

INCLUDE_RODATA("ui/uiengine", D_00493D80);

INCLUDE_RODATA("ui/uiengine", D_00493D90);

INCLUDE_RODATA("ui/uiengine", D_00493DA0);

INCLUDE_RODATA("ui/uiengine", D_00493DB0);

INCLUDE_ASM("ui/uiengine", func_003984E8);

INCLUDE_ASM("ui/uiengine", loadFonts__16cUIFontInterface);

