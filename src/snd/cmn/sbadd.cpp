#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbadd", SNDBANKI_userdatacallback__FP15SNDIPATCHHEADERi);
#ifdef SKIP_ASM
// Hands each of a patch's user data blocks, last first, to every user-data client.
void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int event)
{
    while (patch->numuserdata > 0) {
        SNDUSERDATACBINFO info;
        patch->numuserdata--;
        info.type = event;
        info.pdata = patch->puserdata[patch->numuserdata];
        info.size = patch->userdatasize[patch->numuserdata];
        for (int i = 0; i < sndgs.numuserdataclients; i++) {
            sndgs.userdataclient[i](&info);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDbankadd);
#ifdef SKIP_ASM
// Adds a bank: takes a free banklist entry, copies the bank's IOP part and then its SPU part into newly allocated
// memory 0x1000 bytes at a time, and sets up each patch for both. Returns 7, or 8 when the bank has neither part,
// or -6 when the memory cannot be allocated.
int SNDbankadd(int* pHandle, void* pData)
{
    BANKVER5* hdr = (BANKVER5*)pData;
    BANKLIST* bank;
    int i; // the byte offset in the copy loops, then the patch index
    int size;
    int xfer;
    int state;

    sndgs.bankremove = SNDbankremove;
    *pHandle = SNDBANKI_alloc();
    bank = &sndgs.banklist[*pHandle];
    bank->locked = 1;
    bank->phdr = hdr;
    bank->Unknown04 = 0;
    if (hdr->iopcpusize != 0) {
        bank->Unknown04 = SNDPLATFORM_memalloc(0x100, hdr->iopcpusize + 0x40);
        if (bank->Unknown04 == 0) {
            bank->phdr = 0;
            bank->locked = 0;
            return -6;
        }
        for (i = 0; i < hdr->iopcpusize; i += 0x1000) {
            size = hdr->iopcpusize - i;
            if (size > 0x1000) {
                size = 0x1000;
            }
            xfer = SNDPLATFORM_download(0x100, (char*)hdr + hdr->hdrsize + i, bank->Unknown04 + i, size);
            while (SNDPLATFORM_downloadcomplete(xfer) == 0) {
            }
        }
        state = 0;
        for (i = 0; i < hdr->numpatches; i++) {
            if (hdr->patch[i] != 0) {
                SNDBANKI_asyncresolvepatch(0x100, (TAGGEDPATCH*)((char*)&hdr->patch[i] + hdr->patch[i]), bank->Unknown04, &state);
            }
        }
    }
    bank->Unknown08 = 0;
    if (hdr->spusize != 0) {
        bank->Unknown08 = SNDPLATFORM_memalloc(8, hdr->spusize + 0x30);
        if (bank->Unknown08 == 0) {
            bank->phdr = 0;
            bank->locked = 0;
            return -6;
        }
        for (i = 0; i < hdr->spusize; i += 0x1000) {
            size = hdr->spusize - i;
            if (size > 0x1000) {
                size = 0x1000;
            }
            xfer = SNDPLATFORM_download(8, (char*)hdr + hdr->hdrsize + hdr->iopcpusize + i, bank->Unknown08 + i,
                                 size);
            while (SNDPLATFORM_downloadcomplete(xfer) == 0) {
            }
        }
        state = 0;
        for (i = 0; i < hdr->numpatches; i++) {
            if (hdr->patch[i] != 0) {
                SNDBANKI_asyncresolvepatch(8, (TAGGEDPATCH*)((char*)&hdr->patch[i] + hdr->patch[i]), bank->Unknown08, &state);
            }
        }
    }
    bank->locked = 0;
    if (hdr->spusize != 0 || hdr->iopcpusize != 0) {
        return 7;
    }
    return 8;
}
#endif
