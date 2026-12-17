#ifndef FE_FELOCALE_H
#define FE_FELOCALE_H

#include "common.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"

// The front end's string tables. Only the members used by decompiled code are declared.
class cLocaleFile;

class cFELocale : public cUILocaleInterface {
public:
    cFELocale();
    virtual ~cFELocale();
    virtual void setLanguage(char l);
    virtual unsigned short* getStringByHash(unsigned int StringID);
    virtual unsigned short* getStringByIndex(unsigned int index);
    // Not in the PSP build; setLanguage calls one or the other, by Unknown58.
    void loadFE();
    void loadOV();
    void unloadOV(); // unnamed; cRealFE::gainFocus calls it
    void deleteFile(char FileEntry);
    void loadAllLanguages(bool load); // PSP name; empty
    void deleteAllFiles();
    void addFile(char FileEntry);
    // Loads the common string file of the current language.
    void loadCommon();
    void unloadFE(); // PSP name, from the call order in cGame::gainFocus
    // Inline on the PS2 (the PSP build has it out of line).
    unsigned short* getString(const char* stringID) { return getStringByHash(GetHashValue32(stringID)); }

    /* 0x08 */ cLocaleFile* mpLocaleFile[20]; // 6 in the PSP build
    /* 0x58 */ char Unknown58; // cleared by the constructor
    /* 0x59 */ char Unknown59;
    /* 0x5A */ unsigned short TempString[50]; // PSP name; cSSXApp::initLocale allocates 0xC0 bytes
};

#endif /* FE_FELOCALE_H */
