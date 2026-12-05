#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smidi", SNDI_midigetseqindex__Fi);
#ifdef SKIP_ASM
int SNDI_midigetseqindex(int handle)
{
    int index;

    if (handle < 0) {
        return -8;
    }
    index = handle & 0x1F;
    if (index >= 16) {
        return -8;
    }
    if (D_0050A120[index].seqhandle != handle) {
        return -8;
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", func_003B8DE8);

INCLUDE_ASM("snd/cmn/smidi", func_003B8EE8);

INCLUDE_ASM("snd/cmn/smidi", func_003B8F78);

INCLUDE_ASM("snd/cmn/smidi", func_003B9140);

INCLUDE_ASM("snd/cmn/smidi", func_003B91E0);

INCLUDE_ASM("snd/cmn/smidi", func_003B93C8);

INCLUDE_ASM("snd/cmn/smidi", func_003B94B0);

INCLUDE_ASM("snd/cmn/smidi", func_003B96B8);

INCLUDE_ASM("snd/cmn/smidi", func_003B97D8);

INCLUDE_ASM("snd/cmn/smidi", func_003B9880);

INCLUDE_ASM("snd/cmn/smidi", func_003B98C0);

INCLUDE_ASM("snd/cmn/smidi", SNDseqstop);
