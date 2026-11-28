#include "common.h"
#include "util/mergesort.h"

INCLUDE_ASM("_Unknown/mergesort", mergesort__H2ZPP15tInstanceRecordZ15InstanceCompare_X01X01X01RCX11_v);

#ifdef SKIP_ASM
struct tInstanceRecord;
struct InstanceCompare;

template void mergesort(tInstanceRecord** first, tInstanceRecord** last, tInstanceRecord** result,
                        const InstanceCompare& comp);
#endif
