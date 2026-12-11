// Not placed (w7, 2026-12-11; stays in _UnknownLib on the manager's call). A 0x1C wrapper that drops its first
// argument and calls func_004175C8 with the second: w2 found that is newlib's printf (vfprintf on
// _impure_ptr->_stdout, right after _printf_r; also the gpSndHook1 hook), so this prints a string. It sits between
// realcore's ssort and memfill, and nothing calls it directly. It has no counterpart in the PSP map, in FIFA 2005's
// fifa_z.map (that librealsystemz run of ssort, systask and system_c holds only the MEM_fill and MEM_copy wrappers),
// or in NASCAR 2005's, GoldenEye's or MoH's symbols.tsv (mitsevox/nflstreet2 references).
#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E6428", func_003E6428);
#ifdef SKIP_ASM
extern int func_004175C8(void* arg);

int func_003E6428(int unused, void* arg) {
    return printf((const char*)arg);
}
#endif
