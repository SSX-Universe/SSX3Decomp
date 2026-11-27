#include "common.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "bx/hashname.h"

INCLUDE_ASM("fe/ovstatenewrecord", func_001FB6B8);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FBBD8);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FBCC8);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FBCE0);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FBD20);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FC768);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FC878);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FCEC0);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FD0D8);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FD118);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FD150);

INCLUDE_ASM("fe/ovstatenewrecord", bxLogPrint__FPCce);
#ifdef SKIP_ASM
// The localized name of a peak event (6-11; the enum isn't named yet). 0 for any other value.
// 95.98%: the getStringByHash register pattern (see docs/problematic_functions.md).
unsigned short* func_001FD190(int event)
{
    switch (event) {
    case 6:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk1Race"));
    case 7:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk2Race"));
    case 8:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventAllPeakRace"));
    case 9:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk1Jam"));
    case 10:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk2Jam"));
    case 11:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventAllPeakJam"));
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", func_001FD268);

INCLUDE_ASM("fe/ovstatenewrecord", func_001FD320);

