#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"

// The PS2 graphics manager. Only what decompiled code uses is declared.
class cPS2GraphicsMan {
public:
    void PageFlip(bool flag);
    int GS_ID();
    // Unnamed: does the actual page flip; PageFlip passes true as the second argument.
    void func_00382AF0(bool flag, bool unknownFlag);
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
