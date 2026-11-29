#include "common.h"
#include "fe/messagecenter.h"

INCLUDE_ASM("_Unknown/func_001E3408", func_001E3408__Fv);
#ifdef SKIP_ASM
int func_001E3408()
{
    tUnknownMessageList* list = func_001E39F8();
    int unread = 0;
    for (int i = 0; i < list->Count; i++) {
        if (!(list->ReadFlags & (1 << i))) {
            unread++;
        }
    }
    return unread;
}
#endif
