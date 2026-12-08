// Out-of-line copies of the inlines in bxlist.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/debugfe_1DB528.
#include "common.h"
#include "fe/festatenetbase.h"

INCLUDE_ASM("inline/bxlist_1DB718", clear__t10_List_base2ZPCQ26online5EventZt11BXAllocator1ZPQ26online5Event);
#ifdef SKIP_ASM
template <class T, class Alloc>
void _List_base<T, Alloc>::clear()
{
    _List_node<T>* node = _M_node->_M_next;
    while (node != _M_node) {
        _List_node<T>* next = node;
        node = node->_M_next;
        _M_put_node(next);
    }
    _M_node->_M_next = _M_node;
    _M_node->_M_prev = _M_node;
}

template void _List_base<const online::Event*, BXAllocator<online::Event*> >::clear();
#endif
