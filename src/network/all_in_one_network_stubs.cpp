#include "common.h"

INCLUDE_ASM("network/all_in_one_network_stubs", func_00269EA0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser of network/all_in_one_network. It is the same translation unit: GCC
// emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x267D88), then the stub. Until
// that unit and its inline copies are one file, this unit compiles the initialiser's source so the stub can be compared
// (config/static_inits.txt names the symbols).
#include "network/all_in_one_network.cpp"
#endif
