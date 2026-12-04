#include "common.h"
#include "filesys.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/filterchunk", filterchunk__FP15STREAMHEADERtagP14STREAMCHUNKHDR);
#ifdef SKIP_ASM
// 87.44%: same behaviour; retail schedules the chunk->type load after the blez (docs/problematic_functions.md).
// The tap a chunk goes to: the first filter whose mask and value match its type, or -2 for none.
// The tap a chunk goes to: the first filter whose mask and value match its type, or -2 for none.
int filterchunk(STREAMHEADERtag* stream, STREAMCHUNKHDR* chunk)
{
    int type = chunk->type;
    FILTERSTRUCTtag* filter;
    int i;
    for (i = 0, filter = stream->filter; i < stream->filters; i++, filter++) {
        if ((type & filter->mask) == filter->value) {
            return filter->tapnum;
        }
    }
    return -2;
}
#endif
