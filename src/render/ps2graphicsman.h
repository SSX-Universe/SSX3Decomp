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
    int GetCurrentField(); // the field being displayed (the GS status register's FIELD bit)
};

// Writes GS line primitives into a packet. Only what decompiled code uses is declared.
class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet);

    /* 0x00 */ unsigned long** mppPacket;
    /* 0x04 */ unsigned long* mpUncached; // the packet pointer in the uncached-accelerated segment
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
