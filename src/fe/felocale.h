#ifndef FE_FELOCALE_H
#define FE_FELOCALE_H

#include "common.h"
#include "ui/uiengine.h"

// The front end's string tables. Only the members used by decompiled code are declared.
class cLocaleFile;

class cFELocale : public cUILocaleInterface {
public:
    cFELocale();
    void deleteFile(char file);
    void deleteAllFiles();
    void addFile(char file);
    // Loads the common string file of the current language.
    void loadCommon();

    /* 0x08 */ cLocaleFile* mpLocaleFile[20]; // 6 in the PSP build
    /* 0x58 */ char Unknown58; // cleared by the constructor
};

#endif /* FE_FELOCALE_H */
