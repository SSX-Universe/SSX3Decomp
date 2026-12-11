#include "common.h"
#include "snd.h"


INCLUDE_ASM("snd/cmn/slinklst", SNDLINKI_push__FP11SNDLINKLISTP11SNDLINKNODE);
#ifdef SKIP_ASM
// Puts a node at the front of a list.
void SNDLINKI_push(SNDLINKLIST* plist, SNDLINKNODE* pnode)
{
    pnode->pnext = plist->phead;
    pnode->pprev = 0;
    if (plist->phead) {
        plist->phead->pprev = pnode;
    } else {
        plist->ptail = pnode;
    }
    plist->phead = pnode;
    plist->items++;
}
#endif

INCLUDE_ASM("snd/cmn/slinklst", SNDLINKI_pushtail__FP11SNDLINKLISTP11SNDLINKNODE);
#ifdef SKIP_ASM
// Appends a node to a list.
void SNDLINKI_pushtail(SNDLINKLIST* plist, SNDLINKNODE* pnode)
{
    pnode->pnext = 0;
    pnode->pprev = plist->ptail;
    if (plist->ptail) {
        plist->ptail->pnext = pnode;
    } else {
        plist->phead = pnode;
    }
    plist->ptail = pnode;
    plist->items++;
}
#endif

INCLUDE_ASM("snd/cmn/slinklst", SNDLINKI_pop__FP11SNDLINKLIST);
#ifdef SKIP_ASM
// Takes the first node off a list; null when it is empty.
SNDLINKNODE* SNDLINKI_pop(SNDLINKLIST* plist)
{
    SNDLINKNODE* pnode = plist->phead;
    if (pnode) {
        plist->phead = pnode->pnext;
        if (plist->phead == 0) {
            plist->ptail = 0;
        } else {
            plist->phead->pprev = 0;
        }
        plist->items--;
    }
    return pnode;
}
#endif
