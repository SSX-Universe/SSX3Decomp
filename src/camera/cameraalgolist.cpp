#include "common.h"
#include "camera/cameraalgolist.h"
#include "bx/memman.h"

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
#ifdef SKIP_ASM
void cCameraAlgoList::insert(cCameraAlgorithm* algo, float blendRate, bool deleteAlgorithmOnDestruction)
{
    algo->snapCurrent();
    cCameraAlgoListNode* node = new ("Algorithm List Node", 0x20000000, 0) cCameraAlgoListNode(deleteAlgorithmOnDestruction);
    node->Algorithm = algo;
    if (blendRate == 1.0f) {
        node->Weight = 1.0f;
    } else {
        node->Weight = 0.0f;
    }
    node->BlendRate = blendRate;
    if (Head) {
        Head->Prev = node;
    }
    node->Next = Head;
    Head = node;
    Length++;
}
#endif

INCLUDE_ASM("camera/cameraalgolist", remove__15cCameraAlgoListP19cCameraAlgoListNode);
#ifdef SKIP_ASM
cCameraAlgoListNode* cCameraAlgoList::remove(cCameraAlgoListNode* node)
{
    cCameraAlgoListNode* retNode = node->Next;
    if (node->Prev == 0) {
        Head = node->Next;
    } else {
        node->Prev->Next = node->Next;
    }
    if (node->Next) {
        node->Next->Prev = node->Prev;
    }
    delete node;
    Length--;
    return retNode;
}
#endif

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

INCLUDE_RODATA("camera/cameraalgolist", D_0045B1F0);

