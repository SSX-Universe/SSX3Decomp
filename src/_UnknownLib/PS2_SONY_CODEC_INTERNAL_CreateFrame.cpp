// The out-of-line copy of PS2_SONY_CODEC_INTERNAL::CreateFrame (inline in movie/ps2sonycodec.h; Init inlines it).
// It allocates a frame and puts it on the front of the free list (DLList::AddHead, inlined). PSP:
// PspSonyCodec::CreateFrame.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2sonycodec.h"
#endif
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL_CreateFrame", CreateFrame__23PS2_SONY_CODEC_INTERNALUiUi);
