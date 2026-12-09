#ifndef _UNKNOWN_TUNKNOWNVIFPACKET_H
#define _UNKNOWN_TUNKNOWNVIFPACKET_H

#include "common.h"

// A VIF packet builder (descriptive name; no PSP or July 17 name is known). Its functions sit between
// render/playerlights and render/graphicsman and nothing in retail calls them. An unpack block is opened
// by openUnpack, which reserves one quadword for the STCYCL and UNPACK codes that func_00392E98 writes
// when the block is closed.
struct tUnknownVifPacket {
    void openUnpack(int writeLength, int cycleLength, int format, int vuAddr); // descriptive
    void closeUnpack(int count); // descriptive (devvy: vifPacket_closeUnpack)

    /* 0x00 */ char* Ptr;          // descriptive: the write position
    /* 0x04 */ char Unknown04[0x4];
    /* 0x08 */ char* UnpackStart;  // descriptive: where the open unpack block's codes go
    /* 0x0C */ char Unknown0C[0xC];
    /* 0x18 */ int CycleLength;    // descriptive: STCYCL CL
    /* 0x1C */ int WriteLength;    // descriptive: STCYCL WL
    /* 0x20 */ int Format;         // descriptive: UNPACK vn/vl (0-15)
    /* 0x24 */ int VuAddr;         // descriptive
    /* 0x28 */ int UseTops;        // descriptive: the UNPACK FLG bit, set when VuAddr is nonzero
    /* 0x2C */ int UnpackOpen;     // descriptive
};

#endif /* _UNKNOWN_TUNKNOWNVIFPACKET_H */
