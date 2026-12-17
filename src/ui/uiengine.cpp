#include "common.h"
#include "ui/uistate.h"
#include "ui/uiscreen.h"
#include "bx/memman.h"
#include "render/font.h"
#include "ui/uiengine.h"
#include "render/graphicsman.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
#include "ui/uitext.h"
#include "filesys.h"
#include <string.h>
#include "realmem.h"
#include "shape.h"
#include <stdio.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A4770[] = "%s.lui";
char D_004A4778[] = "UITPage";
char D_004A4780[] = "UI Font";
#endif

INCLUDE_ASM("ui/uiengine", UIAsciiToUnicode__FPUsPCc);
#ifdef SKIP_ASM
// Widens a NUL-terminated byte string to 16-bit characters (bytes are sign-extended).
void UIAsciiToUnicode(unsigned short* pUnicode, const char* pAscii)
{
    for (; *pAscii != 0; pAscii++, pUnicode++) {
        *pUnicode = *pAscii;
    }
    *pUnicode = 0;
}
#endif

INCLUDE_ASM("ui/uiengine", __9cUIEngine);
#ifdef SKIP_ASM
cUIEngine::cUIEngine()
    : mpCustomInterface(0), mpData(0), mpFontInterface(0), mpInput(0), mpLocaleInterface(0), mpSound(0)
{
    mTextureBank.mpTextureTableHeader = 0;
    mTextureBank.mpTexturesIDs = 0;
    mTextureBank.mNumTextureIDs = 0;
    mTextureBank.mpElements = 0;
    mTextureBank.mNumElements = 0;
    mAnimBank.mpEngine = this;
    mTextureBank.mpEngine = this;
}
#endif

INCLUDE_ASM("ui/uiengine", _$_9cUIEngine);
#ifdef SKIP_ASM
// The font and locale interfaces are not deleted here.
cUIEngine::~cUIEngine()
{
    delete mpCustomInterface;
    delete[] mpData;
    delete mpInput;
    delete mpSound;
}
#endif

INCLUDE_ASM("ui/uiengine", loadFile__9cUIEnginePCc);
#ifdef SKIP_ASM
// Loads name.lui and hands its blocks to the animation and texture banks.
bool cUIEngine::loadFile(const char* pszFilename)
{
    char path[100];
    sprintf(path, "%s.lui", pszFilename);
    mpData = FILE_load(path, 0);
    mAnimBank.setData(getAnimBlock());
    mTextureBank.setData(pszFilename, getTextureBlock());
    return true;
}
#endif

INCLUDE_ASM("ui/uiengine", addScreenByHashName__9cUIEngineP8cUIStateUiP9cUIScreen);
#ifdef SKIP_ASM
// Adds the named screen to the state: a new one unless one is passed in.
cUIScreen* cUIEngine::addScreenByHashName(cUIState* pState, unsigned int hashname, cUIScreen* pScreen)
{
    tUIScreenBlock* block = getScreenBlock();
    tUIScreenTableEntry* entry = 0;
    tUIScreenTableEntry* next = reinterpret_cast<tUIScreenTableEntry*>(block + 1);
    for (unsigned int i = 0; i < block->mNumScreens; i++, next++) {
        if (next->mHashName == hashname) {
            entry = next;
            break;
        }
    }
    tUIScreenHeader* header = reinterpret_cast<tUIScreenHeader*>(reinterpret_cast<char*>(block) + entry->mOffset);
    if (!pScreen) {
        pScreen = new ("UIScreen", 0x100, 0) cUIScreen(pState);
    }
    pScreen->setData(header);
    pState->addScreen(pScreen);
    pScreen->createAllObjects();
    return pScreen;
}
#endif

INCLUDE_ASM("ui/uiengine", render2D__9cUIEngine);
#ifdef SKIP_ASM
// The graphics manager's default draw state (see docs/unnamed_symbols.md).

// Draws the state stack on a 640x480 orthographic screen with the UI's draw state.
void cUIEngine::render2D()
{
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f, false, true);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetDepthMask(GM_ZMASK_ON);
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
    mStateStack.render2D();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("ui/uiengine", render3D__9cUIEngine);
#ifdef SKIP_ASM
void cUIEngine::render3D()
{
    mStateStack.render3D();
}
#endif

INCLUDE_ASM("ui/uiengine", update__9cUIEngine);
#ifdef SKIP_ASM
void cUIEngine::update()
{
    mpInput->update();
    mStateStack.update();
}
#endif

INCLUDE_ASM("ui/uiengine", _$_14cUITextureBank);
#ifdef SKIP_ASM
cUITextureBank::~cUITextureBank()
{
    for (int i = 0; i < mNumTextureIDs; i++) {
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mpTexturesIDs[i]);
    }
    delete[] mpTexturesIDs;
    delete[] mpElements;
}
#endif

INCLUDE_ASM("ui/uiengine", setData__14cUITextureBankPCcPc);
#ifdef SKIP_ASM
// Loads the images of <name>_1.ssh as textures, then makes one element per entry of the texture table.
void cUITextureBank::setData(const char* pShapeName, char* pData)
{
    char fileName[100];
    sprintf(fileName, "%s_1.ssh", pShapeName);
    char* file = FILE_loadpack(fileName, 0x3000100);
    mNumTextureIDs = INLINESHAPE_count(file);
    mpTexturesIDs = new ("UITextureIDs", 0, 0) int[mNumTextureIDs];
    memset(mpTexturesIDs, 0xFF, mNumTextureIDs * 4);
    for (int i = 0; i < mNumTextureIDs; i++) {
        SHAPE* shape = static_cast<SHAPE*>(INLINESHAPE_pointer(file, i));
        if (shape) {
            mpTexturesIDs[i] = cGraphicsMan::TheGraphicsMan->AddTexture(shape, "UITPage",
                                                                        GM_TEXTYPE_DYNAMIC, true, -1);
        }
    }
    MEM_free(file);
    mpTextureTableHeader = reinterpret_cast<tUITextureTableHeader*>(pData);
    tUITextureTableEntry* entry = reinterpret_cast<tUITextureTableEntry*>(mpTextureTableHeader + 1);
    mNumElements = mpTextureTableHeader->mNumEntries;
    mpElements = new ("UITextureELs", 0, 0) cTextureElement[mNumElements];
    memset(mpElements, 0xFF, mNumElements * 4);
    for (int j = 0; j < mNumElements; j++, entry++) {
        mpElements[j].mTop = entry->mTop;
        mpElements[j].mLeft = entry->mLeft;
        mpElements[j].mBottom = entry->mBottom;
        mpElements[j].mRight = entry->mRight;
        mpElements[j].mHashID = entry->mHashID;
        mpElements[j].mSourceShape = mpTexturesIDs[entry->mShape];
    }
}
#endif

INCLUDE_ASM("ui/uiengine", getElementByHashname__14cUITextureBankUi);
#ifdef SKIP_ASM
cTextureElement* cUITextureBank::getElementByHashname(unsigned int hashname)
{
    for (int i = 0; i < mNumElements; i++)
    {
        if (mpElements[i].mHashID == hashname)
        {
            return &mpElements[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiengine", getTextureByHashname__14cUITextureBankUi);
#ifdef SKIP_ASM
unsigned int cUITextureBank::getTextureByHashname(unsigned int hash)
{
    for (int i = 0; i < mNumElements; i++) {
        if (mpElements[i].mHashID == hash) {
            return mpElements[i].mSourceShape;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiengine", getFontByHashName__16cUIFontInterfaceUi);
#ifdef SKIP_ASM
cFont* cUIFontInterface::getFontByHashName(unsigned int hashname)
{
    for (char i = 0; i < mFontCount; i++) {
        if (mFontEntry[i].getHashName() == hashname) {
            return mFontEntry[i].getFont();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiengine", purgeFonts__16cUIFontInterface);
#ifdef SKIP_ASM
void cUIFontInterface::purgeFonts()
{
    for (int i = 0; i < mFontCount; i++) {
        delete mFontEntry[i].getFont();
        mFontEntry[i].setFileName(0);
        mFontEntry[i].setHashName(0);
    }
    mFontCount = 0;
}
#endif

INCLUDE_ASM("ui/uiengine", addFontEntry__16cUIFontInterfaceiPcUi);
#ifdef SKIP_ASM
void cUIFontInterface::addFontEntry(int index, char* pszFontName, unsigned int hashID)
{
    if (mFontCount < 4) {
        mFontEntry[index].setFileName(pszFontName);
        mFontEntry[index].setHashName(hashID);
        mFontCount++;
    }
}
#endif

INCLUDE_RODATA("ui/uiengine", D_00493D80);

INCLUDE_RODATA("ui/uiengine", D_00493D90);

INCLUDE_RODATA("ui/uiengine", D_00493DA0);

INCLUDE_RODATA("ui/uiengine", D_00493DB0);

INCLUDE_ASM("ui/uiengine", setData__16cUIFontInterfaceP18tUIFontTableHeader);
#ifdef SKIP_ASM
void cUIFontInterface::setData(tUIFontTableHeader* header)
{
    mpFontTableHeader = header;
    tUIFontTableEntry* entry = reinterpret_cast<tUIFontTableEntry*>(header + 1);
    for (unsigned int i = 0; i < mpFontTableHeader->mNumEntries; i++) {
        addFontEntry(i, reinterpret_cast<char*>(entry + 1), entry->mHashName);
        entry = reinterpret_cast<tUIFontTableEntry*>(reinterpret_cast<char*>(entry + 1) + entry->mNameSize);
    }
}
#endif

INCLUDE_ASM("ui/uiengine", loadFonts__16cUIFontInterface);
#ifdef SKIP_ASM
void cUIFontInterface::loadFonts()
{
    for (int i = 0; i < mFontCount; i++) {
        setFont(i, new ("UI Font", 0, 0) cFont(mFontEntry[i].getFileName(), 0));
    }
}
#endif

