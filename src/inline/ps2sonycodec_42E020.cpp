// Out-of-line copies of movie/ps2sonycodec.h's inlines (PS2_SONY_CODEC_INTERNAL), and its type-info function.
// In retail they follow libgcc's _umoddi3 at the end of the executable (linkonce copies; see src/inline/README.md).
// movieplayer.h's pragma is needed too: the type-info function refers to RCMP::CODEC's.
#ifdef SKIP_ASM
#pragma implementation "movieplayer.h"
#pragma implementation "ps2sonycodec.h"
#endif
#include "common.h"
#include "movie/ps2sonycodec.h"

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL::CreateFrame (inline in movie/ps2sonycodec.h; Init inlines it).
// It allocates a frame and puts it on the front of the free list (DLList::AddHead, inlined). PSP:
// PspSonyCodec::CreateFrame.
INCLUDE_ASM("inline/ps2sonycodec_42E020", CreateFrame__23PS2_SONY_CODEC_INTERNALUiUi);

INCLUDE_ASM("inline/ps2sonycodec_42E020", func_0042E0B0__Fv);
#ifdef SKIP_ASM
void func_0042E0B0() {}
#endif

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's placement new[] (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __vn__23PS2_SONY_CODEC_INTERNALUiPv);

INCLUDE_ASM("inline/ps2sonycodec_42E020", func_0042E0C0__Fv);
#ifdef SKIP_ASM
void func_0042E0C0() {}
#endif

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's placement new (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __nw__23PS2_SONY_CODEC_INTERNALUiPv);

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's operator delete[] (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __vd__23PS2_SONY_CODEC_INTERNALPv);

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's operator delete (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __dl__23PS2_SONY_CODEC_INTERNALPv);

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's operator new[] with an allocation name (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __vn__23PS2_SONY_CODEC_INTERNALUiPCciii);

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's operator new with an allocation name (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __nw__23PS2_SONY_CODEC_INTERNALUiPCciii);

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's operator new[] (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __vn__23PS2_SONY_CODEC_INTERNALUi);

// The out-of-line copy of PS2_SONY_CODEC_INTERNAL's operator new (inline in movie/ps2sonycodec.h).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __nw__23PS2_SONY_CODEC_INTERNALUi);

// PS2_SONY_CODEC_INTERNAL's type-info function (built with -frtti, see configure.py).
INCLUDE_ASM("inline/ps2sonycodec_42E020", __tf23PS2_SONY_CODEC_INTERNAL);
