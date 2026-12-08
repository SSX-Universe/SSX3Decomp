// cAppModule's inline destructor and out-of-line methods, then cDebugScreen's inline destructor
// (#pragma implementation of fe/debugfe.h; both vtables are next to each other in retail).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "debugfe.h"
#endif
#include "_Unknown/cAppModule.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/cAppModule", _$_10cAppModule);

INCLUDE_ASM("_Unknown/cAppModule", purge__10cAppModule);
#ifdef SKIP_ASM
void cAppModule::purge() {}
#endif

INCLUDE_ASM("_Unknown/cAppModule", gainFocus__10cAppModule);
#ifdef SKIP_ASM
void cAppModule::gainFocus() {}
#endif

INCLUDE_ASM("_Unknown/cAppModule", _$_12cDebugScreen);
