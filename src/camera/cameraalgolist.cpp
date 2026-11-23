#include "common.h"
#include "camera/cameraalgolist.h"

INCLUDE_ASM("camera/cameraalgolist", __15cCameraAlgoList);
#ifdef SKIP_ASM
cCameraAlgoList::cCameraAlgoList()
{
    Head = 0;
    Length = 0;
}
#endif

