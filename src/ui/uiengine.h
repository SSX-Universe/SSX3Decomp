#ifndef UI_UIENGINE_H
#define UI_UIENGINE_H
#pragma interface

#include "common.h"
#include "ui/uistatestack.h"
#include "ui/uianimation.h"

class cUIEngine;
class cUIState;
class cUIScreen;
class cFont;

// The font table of a .lui file (PSP name); mNumEntries entries follow it.
struct tUIFontTableHeader {
    /* 0x0 */ unsigned int mNumEntries;
};

// One font table entry; no source name. The file name follows, mNameSize bytes of it.
struct tUIFontTableEntry {
    /* 0x0 */ unsigned int mHashName;
    /* 0x4 */ int mNameSize;
};

// The UI's fonts. Only the font table is declared; each entry is 0xC bytes (hash, file name, font).
struct cUIFontEntry {
    cUIFontEntry() : mHashID(0), mpFileName(0), mpFont(0) {}
    cFont* getFont() { return mpFont; }
    unsigned int getHashName() const { return mHashID; }
    const char* getFileName() const { return mpFileName; }
    void setFont(cFont* font) { mpFont = font; }
    void setHashName(unsigned int hashName) { mHashID = hashName; }
    void setFileName(const char* pFileName) { mpFileName = pFileName; }

    /* 0x0 */ unsigned int mHashID;
    /* 0x4 */ const char* mpFileName;
    /* 0x8 */ cFont* mpFont;
};

class cUIFontInterface {
public:
    cUIFontInterface() : mpFontTableHeader(0), mFontCount(0), mpEngine(0), mpFontPath(0), mpFontExt(0) {}
    ~cUIFontInterface() { purgeFonts(); }
    void setData(tUIFontTableHeader* header); // PSP name
    cFont* getFont(unsigned char index) { return mFontEntry[index].getFont(); }
    void addFontEntry(int index, char* pFileName, unsigned int hashName);
    cFont* getFontByHashName(unsigned int hashName);
    void purgeFonts();
    void loadFonts();
    void setFont(char index, cFont* font) { mFontEntry[index].setFont(font); }

    /* 0x00 */ tUIFontTableHeader* mpFontTableHeader;
    /* 0x04 */ cUIFontEntry mFontEntry[4];
    /* 0x34 */ char mFontCount;
    /* 0x38 */ cUIEngine* mpEngine;
    /* 0x3C */ char* mpFontPath;
    /* 0x40 */ char* mpFontExt;
};

// Localised string lookup used by the UI. Size 0x8, vtable pointer at 0x4. The virtual order is from the
// PSP build's declarations and the July 17 prototype's vtable (slot 2 = setDisplayMode); PS2 code
// confirms slot 4 (getStringByHash).
class cUILocaleInterface {
public:
    // Display option flags.
    struct tAttrLocale {
        tAttrLocale();

        // The PSP build declares bits 0-4 as bit fields: mLocaleTest, mObjPivot, mTextBox, mTextNumChar and
        // mTextRefresh.
        char mFlags;
    };

    cUILocaleInterface() : mDisplayMode(0), mLanguage(0), mNumLanguages(0) {}
    virtual ~cUILocaleInterface() {}
    virtual void setDisplayMode(char mode);
    virtual void setLanguage(char language);
    virtual unsigned short* getStringByHash(unsigned int hash);
    // getStringByIndex is cFELocale's own virtual: retail's vtable here ends with getStringByHash.
    void setTextNumCharFlag(bool flag); // PSP name

    /* 0x0 */ char mDisplayMode;
    /* 0x1 */ char mLanguage;
    /* 0x2 */ char mNumLanguages;
    /* 0x3 */ tAttrLocale mAttrLocale;
    // vtable pointer at 0x4
};

// One texture rectangle in a UI texture bank. Size 0x20.
class cTextureElement {
public:
    cTextureElement()
        : mSourceShape(-1), mWidth(1.0f), mHeight(1.0f), mTop(0.0f), mLeft(0.0f), mRight(1.0f), mBottom(1.0f)
    {
    }

    /* 0x00 */ int mSourceShape;
    /* 0x04 */ float mWidth;
    /* 0x08 */ float mHeight;
    /* 0x0C */ float mTop;
    /* 0x10 */ float mLeft;
    /* 0x14 */ float mRight;
    /* 0x18 */ float mBottom;
    /* 0x1C */ unsigned int mHashID;

    // PSP names: draws the texture once over rect (flags as for renderTiled); render2 only the bottom fillFraction of
    // it, like a fill gauge; renderRot with the corners transformed by transform.
    void render(struct tRect rect, struct tARGB colour, int flags);
    void render2(struct tRect rect, struct tARGB colour, int flags, float fillFraction);
    void renderRot(struct tRect rect, struct t3Matrix transform, struct tARGB colour, int flags);
    // PSP name: draws the texture tx times across and ty times down rect, cropping the last row and column. Flag bit
    // 0 mirrors it horizontally, bit 1 vertically, bit 2 turns it 90 degrees.
    void renderTiled(struct tRect rect, struct tARGB colour, int flags, float tx, float ty);
    // PSP name: renderTiled with every tile's corners transformed by transform.
    void renderRotTiled(struct tRect rect, struct t3Matrix transform, struct tARGB colour, int flags, float tx,
                        float ty);
};

// The texture table of a .lui file (PSP name); its entries follow it.
struct tUITextureTableHeader {
    /* 0x0 */ unsigned int mNumEntries;
};

// One texture table entry; no source name.
struct tUITextureTableEntry {
    /* 0x00 */ unsigned int mHashID;
    /* 0x04 */ char Unknown04;
    /* 0x05 */ unsigned char mShape; // which image of the .ssh file
    /* 0x06 */ char Unknown06[0x2];
    /* 0x08 */ float mLeft;
    /* 0x0C */ float mTop;
    /* 0x10 */ float mRight;
    /* 0x14 */ float mBottom;
};

// The start of a loaded .lui file: where its blocks are, from the start of the file.
struct tUIHeaderBlock {
    /* 0x00 */ char mSignature[4];
    /* 0x04 */ float mCookie;
    /* 0x08 */ int mAnimBlockOffset;
    /* 0x0C */ unsigned int mScreenBlockOffset;
    /* 0x10 */ int mTextureBlockOffset;
};

// The screen table: mNumScreens entries follow (PSP name; the entry type has no PSP name).
struct tUIScreenBlock {
    /* 0x0 */ unsigned int mNumScreens;
};

// One screen table entry: the screen's hash name and its header's offset from the table.
struct tUIScreenTableEntry {
    /* 0x0 */ unsigned int mHashName;
    /* 0x4 */ unsigned int mOffset;
};
class cUIInput;
class cUISoundInterface;

// The UI's textures. Same layout as the PSP build. Only the members used by decompiled code are declared.
class cUITextureBank {
public:
    ~cUITextureBank();
    cTextureElement* getElementByHashname(unsigned int hash);
    unsigned int getTextureByHashname(unsigned int hash); // PSP name
    void setData(const char* pFileName, char* pData);

    /* 0x00 */ tUITextureTableHeader* mpTextureTableHeader;
    /* 0x04 */ int* mpTexturesIDs;
    /* 0x08 */ int mNumTextureIDs;
    /* 0x0C */ cTextureElement* mpElements;
    /* 0x10 */ int mNumElements;
    /* 0x14 */ cUIEngine* mpEngine;
};

// The game's hooks into the UI engine. Size 0x8, vtable pointer at 0x4; virtual order from the PSP build's
// declarations.
class cUICustomInterface {
public:
    cUICustomInterface(cUIEngine* engine) : mpEngine(engine) {}
    virtual ~cUICustomInterface() {}
    virtual void onUpdate() {}
    virtual bool onScreenEvent(cUIScreen* screen, unsigned int event) { return false; }
    virtual cUIState* getNextState(cUIState* state, int id) { return 0; }
    virtual cUIState* getPrevState(cUIState* state, int id) { return 0; }

    /* 0x0 */ cUIEngine* mpEngine;
    // vtable pointer at 0x4
};

// The UI engine. Size 0x70. Only the members used by decompiled code are declared.
class cUIEngine {
public:
    cUIEngine();
    ~cUIEngine();
    void render2D();
    void render3D(); // PSP name
    void update();
    bool loadFile(const char* pName);
    const tUIHeaderBlock* getHeaderBlock() const { return reinterpret_cast<const tUIHeaderBlock*>(mpData); }
    tUIScreenBlock* getScreenBlock() const
    {
        return reinterpret_cast<tUIScreenBlock*>(mpData + getHeaderBlock()->mScreenBlockOffset);
    }
    char* getAnimBlock() const { return mpData + getHeaderBlock()->mAnimBlockOffset; }
    char* getTextureBlock() const { return mpData + getHeaderBlock()->mTextureBlockOffset; }
    cUIFontInterface* getFontInterface() { return mpFontInterface; }
    void setFontInterface(cUIFontInterface* fontInterface) { mpFontInterface = fontInterface; } // PSP name
    void setInput(cUIInput* input) { mpInput = input; } // PSP name
    void setLocaleInterface(cUILocaleInterface* locale) { mpLocaleInterface = locale; } // PSP name
    void setSoundInterface(cUISoundInterface* sound) { mpSound = sound; } // PSP name
    cUILocaleInterface* getLocaleInterface() { return mpLocaleInterface; }
    cUIScreen* addScreenByHashName(cUIState* state, unsigned int hashName, cUIScreen* screen);
    cUICustomInterface* getCustomInterface() { return mpCustomInterface; }
    cUIAnimationBank* getAnimBank() { return &mAnimBank; }
    cUIStateStack* getStateStack() { return &mStateStack; }
    cTextureElement* getElement(unsigned int hash) { return mTextureBank.getElementByHashname(hash); }

    /* 0x00 */ cUICustomInterface* mpCustomInterface;
    /* 0x04 */ char* mpData;
    /* 0x08 */ cUIFontInterface* mpFontInterface;
    /* 0x0C */ cUIInput* mpInput;
    /* 0x10 */ cUILocaleInterface* mpLocaleInterface;
    /* 0x14 */ cUISoundInterface* mpSound;
    /* 0x18 */ cUIStateStack mStateStack;
    /* 0x50 */ cUIAnimationBank mAnimBank;
    /* 0x58 */ cUITextureBank mTextureBank;
};


// Out-of-line copies in inline/uiengine_1DCBD8 (#pragma implementation).

// Mode 2 turns on the text character-count option.
inline void cUILocaleInterface::setDisplayMode(char mode)
{
    mDisplayMode = mode;
    setTextNumCharFlag(mode == 2);
}

inline void cUILocaleInterface::setLanguage(char language)
{
    mLanguage = language;
}

inline cUILocaleInterface::tAttrLocale::tAttrLocale()
{
    mFlags &= ~0x1F; // clears the five option bits
}

// Bit 3 of mAttrLocale (the PSP's mTextNumChar): retail writes it through the word that starts the object.
inline void cUILocaleInterface::setTextNumCharFlag(bool flag)
{
    struct tLocaleWord {
        unsigned int mOther : 27;
        unsigned int mTextNumChar : 1;
    };
    reinterpret_cast<tLocaleWord*>(this)->mTextNumChar = flag != 0;
}

inline unsigned short* cUILocaleInterface::getStringByHash(unsigned int hash)
{
    return 0;
}

#endif /* UI_UIENGINE_H */
