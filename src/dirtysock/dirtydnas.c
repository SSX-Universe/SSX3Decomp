#include "common.h"
#include "dirtyelf.h"
#include "dnas.h"
#include "eekernel.h"

// The DNAS overlay's entry points, looked up by DirtyDnasInit.
extern int (*_DirtyDnasRelInit)(void* param, int flags);
extern int (*_DirtyDnasRelUpdt)(int idle);
extern int (*_DirtyDnasRelExit)(void* result);

extern char _dnasimports[]; // what the overlay's "_reloctable" slots are filled with; ends where func_003FD908 starts
void func_003FD908__Fv(void);

INCLUDE_ASM("dirtysock/dirtydnas", DirtyDnasInit);
#ifdef SKIP_ASM
int DirtyDnasInit(void* data, int size)
{
    DirtyElfT elf;
    DirtyElfImportsT imports;
    char* table;

    if (!DirtyElfParse(&elf, (char*)data, size)) {
        return -1;
    }
    table = DirtyElfGetSymbolAddrByName(&elf, "_reloctable");
    if (table == 0) {
        return -2;
    }
    imports.size = (char*)func_003FD908__Fv - _dnasimports;
    imports.base = table;
    imports.table = _dnasimports;
    DirtyElfRelocate(&elf, &imports);
    _DirtyDnasRelInit = (int (*)(void*, int))DirtyElfGetSymbolAddrByName(&elf, "DirtyDnasRelInit");
    if (_DirtyDnasRelInit == 0) {
        return -3;
    }
    _DirtyDnasRelUpdt = (int (*)(int))DirtyElfGetSymbolAddrByName(&elf, "DirtyDnasRelUpdt");
    if (_DirtyDnasRelUpdt == 0) {
        return -4;
    }
    _DirtyDnasRelExit = (int (*)(void*))DirtyElfGetSymbolAddrByName(&elf, "DirtyDnasRelExit");
    if (_DirtyDnasRelExit == 0) {
        return -5;
    }
    FlushCache(0);
    FlushCache(2);
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/dirtydnas", DirtyDnasStart);
#ifdef SKIP_ASM
// 88.0%: v0/v1 swapped, see docs/problematic_functions.md
void DirtyDnasStart(struct tUnknownDNASParam* param)
{
    _DirtyDnasRelInit(param, 0x1020000);
}
#endif

INCLUDE_ASM("dirtysock/dirtydnas", DirtyDnasUpdate);
#ifdef SKIP_ASM
int DirtyDnasUpdate(int idle)
{
    return _DirtyDnasRelUpdt(idle);
}
#endif

INCLUDE_ASM("dirtysock/dirtydnas", DirtyDnasStop);
#ifdef SKIP_ASM
int DirtyDnasStop(void* result)
{
    return _DirtyDnasRelExit(result);
}
#endif

INCLUDE_ASM("dirtysock/dirtydnas", DirtyDnasExecute);
#ifdef SKIP_ASM
// 98.5%: v0/v1 and s1/s2 swapped, see docs/problematic_functions.md
int DirtyDnasExecute(struct tUnknownDNASParam* param, void* result, int (*callback)(void* context), void* context)
{
    _DirtyDnasRelInit(param, 0x1020000);
    while (_DirtyDnasRelUpdt(callback(context) == 0) == 1) {
    }
    return _DirtyDnasRelExit(result);
}
#endif
