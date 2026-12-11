#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6B80", IopRpcVoipIsActive);
#ifdef SKIP_ASM
extern int IopRpcGetStatus(void);

int IopRpcVoipIsActive(void) {
    return IopRpcGetStatus() & 1;
}
#endif
