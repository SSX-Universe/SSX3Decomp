#include "common.h"
#include "fe/fesound.h"

INCLUDE_ASM("_Unknown/cOVSound", _$_8cOVSound);
#ifdef SKIP_ASM
cOVSound::~cOVSound() {}
#endif

INCLUDE_ASM("_Unknown/cOVSound", soundInitialize__8cOVSound);
#ifdef SKIP_ASM
void cOVSound::soundInitialize() {}
#endif

INCLUDE_ASM("_Unknown/cOVSound", soundShutdown__8cOVSound);
#ifdef SKIP_ASM
void cOVSound::soundShutdown() {}
#endif
