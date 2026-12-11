#include "common.h"

// The end of the DNAS import table: dirtydnas.c takes its size as this function's address minus _dnasimports.
INCLUDE_ASM("dirtysock/dnasimportsend", _dnasimportsend__Fv);
#ifdef SKIP_ASM
void _dnasimportsend() {}
#endif
