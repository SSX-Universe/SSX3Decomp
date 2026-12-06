#include "common.h"
#include "online/lobbyman.h"

// The account record's constructor (LobbyMan's constructor builds the two at +0x260 and +0x2B0).
INCLUDE_ASM("_Unknown/cBXString_cBXString", __18tUnknownNetAccount);
#ifdef SKIP_ASM
tUnknownNetAccount::tUnknownNetAccount() {}
#endif
