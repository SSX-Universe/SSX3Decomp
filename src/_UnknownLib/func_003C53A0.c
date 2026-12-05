#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C53A0", func_003C53A0);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.stealequalpriorityvoices.
int func_003C53A0(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.stealequalpriorityvoices = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
