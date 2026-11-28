//Known file in project
#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"

// The PS2 graphics manager (the PSP build's cPSPGraphicsMan). Only what decompiled code uses is declared.
class cPS2GraphicsMan {
public:
    int GetCurrentField(); // the field being displayed (the GS status register's FIELD bit)
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
