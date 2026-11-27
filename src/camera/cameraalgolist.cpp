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

INCLUDE_ASM("camera/cameraalgolist", _$_15cCameraAlgoList);
#ifdef SKIP_ASM
cCameraAlgoList::~cCameraAlgoList()
{
    removeAll();
}
#endif

INCLUDE_ASM("camera/cameraalgolist", insert__15cCameraAlgoListP16cCameraAlgorithmfb);

INCLUDE_ASM("camera/cameraalgolist", remove__15cCameraAlgoListP19cCameraAlgoListNode);

INCLUDE_ASM("camera/cameraalgolist", removeAll__15cCameraAlgoList);
#ifdef SKIP_ASM
void cCameraAlgoList::removeAll()
{
    cCameraAlgoListNode* node = begin();
    while (node) {
        cCameraAlgoListNode* next = node->getNext();
        delete node;
        node = next;
    }
    Length = 0;
    Head = 0;
}
#endif

