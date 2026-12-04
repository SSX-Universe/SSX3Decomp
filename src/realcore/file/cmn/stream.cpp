#include "common.h"
#include "stream.h"
#include "realfile.h"

int validatehandle(int handle, STREAMHEADERtag** stream, TAPSTRUCTtag** tap);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_overhead);
#ifdef SKIP_ASM
// Bytes a stream needs besides its buffer: the header, its requests, filters and taps, and 0x40 of alignment.
int STREAM_overhead(int requests, int filters, int taps)
{
    return sizeof(STREAMHEADERtag) + requests * sizeof(REQUESTSTRUCTtag) + filters * sizeof(FILTERSTRUCTtag)
         + taps * sizeof(TAPSTRUCTtag) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_create);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0948);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_destroy);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0AD8);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0B28);

INCLUDE_ASM("realcore/file/cmn/stream", decbufferusage__8RealFilePQ28RealFile12STREAMHEADERi);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0BF8);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0C58);
#ifdef SKIP_ASM
int func_003E0C58(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->tapnum;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuefile);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0D80);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_cancelrequest);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_kill);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_get);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_release);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E14C8);
#ifdef SKIP_ASM
int func_003E14C8(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->gettable;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", func_003E14F8);
#ifdef SKIP_ASM
int func_003E14F8(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->state;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_isendofstream);
