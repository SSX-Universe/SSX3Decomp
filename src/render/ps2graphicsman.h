//Known file in project
#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"

// The PS2 graphics manager. Only what decompiled code uses is declared.
class cPS2GraphicsMan {
public:
    cPS2GraphicsMan(); // cGraphicsMan::construct allocates it (0x75E0 bytes, tag "PS2GraphicsMan")
    void PageFlip(bool flag);
    int GS_ID();
    int GS_Revision();
    int WaitVSync();
    // Unnamed: does the actual page flip; PageFlip passes true as the second argument.
    void func_00382AF0(bool flag, bool unknownFlag);
// The PS2 graphics manager (the PSP build's cPSPGraphicsMan). Only what decompiled code uses is declared.
    int GetCurrentField(); // the field being displayed (the GS status register's FIELD bit)
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
