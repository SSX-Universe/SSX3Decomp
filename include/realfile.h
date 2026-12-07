#ifndef REALFILE_H
#define REALFILE_H

// EA realcore stream library (realcore/file/cmn/stream): layouts from the PSP debug info, sizes from the PS2 asm.
// hlafile has its own, different REQUESTSTRUCTtag, defined in hlafile.cpp.

#include "mutex.h"

struct TAPSTRUCTtag;

// A buffered read request on a stream. Size 0x124 on the PS2.
struct REQUESTSTRUCTtag {
    /* 0x000 */ int id;       // low byte: index in the stream's request array
    /* 0x004 */ int active;   // cleared when the request is freed; 3 and 4 are later states (readcallback)
    /* 0x008 */ REQUESTSTRUCTtag* prevreq;
    /* 0x00C */ REQUESTSTRUCTtag* nextreq;
    /* 0x010 */ int Unknown10;      // 1: read up to Unknown118 instead of until a short read (readcallback)
    /* 0x014 */ char Unknown14[0x100]; // the queued file's name (STREAM_queuefile copies up to 0xFF chars)
    /* 0x114 */ char* Unknown114;   // STREAM_queuemem's data
    /* 0x118 */ int Unknown118;     // STREAM_queuefile's offset; the offset reads stop at when Unknown10 is 1
    /* 0x11C */ int Unknown11C;     // STREAM_queuefile's id argument
    /* 0x120 */ char* Unknown120;   // the stream's datatail when the request starts (startnextrequest)
};

// Routes chunks whose (type & mask) == value to a tap. Size 0xC.
struct FILTERSTRUCTtag {
    /* 0x0 */ int mask;
    /* 0x4 */ int value;
    /* 0x8 */ int tapnum;
};

// A chunk header in the stream data. Size 0x8.
struct STREAMCHUNKHDR {
    /* 0x0 */ int type;
    /* 0x4 */ int size;
};

// A stream. Size 0x180.
struct STREAMHEADERtag {
    /* 0x000 */ int id; // 'STRM' while the stream is valid
    /* 0x004 */ MUTEX mutex;
    /* 0x014 */ REQUESTSTRUCTtag* request;
    /* 0x018 */ int requests;
    /* 0x01C */ FILTERSTRUCTtag* filter;
    /* 0x020 */ int filters;
    /* 0x024 */ TAPSTRUCTtag* tap;
    /* 0x028 */ int taps;
    /* 0x02C */ char* actualbufferstart;
    /* 0x030 */ char* bufferstart;
    /* 0x034 */ char* bufferend;
    /* 0x038 */ volatile int state;
    /* 0x03C */ int prioritylow;
    /* 0x040 */ int priorityhigh;
    /* 0x044 */ int greedylevel;
    /* 0x048 */ int greedystate;
    /* 0x04C */ int bufferusage;
    /* 0x050 */ char* datastart;
    /* 0x054 */ char* datatail;
    /* 0x058 */ char* dataend;
    /* 0x05C */ REQUESTSTRUCTtag* firstreq;
    /* 0x060 */ REQUESTSTRUCTtag* curreq;
    /* 0x064 */ REQUESTSTRUCTtag* lastreq;
    /* 0x068 */ REQUESTSTRUCTtag* freereq;
    /* 0x06C */ char fname[256];
    /* 0x16C */ int fhandle;
    /* 0x170 */ int foffset;
    /* 0x174 */ int fop;
    /* 0x178 */ int readsize;
    /* 0x17C */ int readblocksize;
};

// A reader's tap on a stream. Size 0x10.
struct TAPSTRUCTtag {
    /* 0x0 */ STREAMHEADERtag* stream;
    /* 0x4 */ int tapnum;
    /* 0x8 */ int gettable;
    /* 0xC */ char* getptr;
};

void restartstream(STREAMHEADERtag* stream, int priority);

#endif /* REALFILE_H */
