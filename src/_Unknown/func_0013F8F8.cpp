#include "common.h"
#include "util/mergesort.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/func_0013F8F8", mergesort____H2ZPP15tInstanceRecordZ15InstanceCompare_X01X01X01RCX11_v);
#ifdef SKIP_ASM
template void mergesort__(tInstanceRecord** first, tInstanceRecord** last, tInstanceRecord** result,
                          const InstanceCompare& comp);
#endif
