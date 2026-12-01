#include "common.h"
#include "fe/fepopupmultiplayermode.h"

INCLUDE_ASM("_Unknown/func_001E04F8", getData__29cFEPopupSelectMultiplayerModei);
#ifdef SKIP_ASM
// Returns the chosen mode (PSP: mMultiMode) as the data pointer.
void* cFEPopupSelectMultiplayerMode::getData(int) {
    return reinterpret_cast<void*>(static_cast<int>(mMultiMode));
}
#endif
