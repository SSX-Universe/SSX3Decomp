// Out-of-line copies of movie/movieplayer.h's RCMP inlines (CODEC, DECODER, RCMP_SYSTEM, AV_MS_TIMER) and their
// type-info functions, after ps2sonycodec's run at the end of the executable (see src/inline/README.md). The
// DECODER allocation operators, GetCodecIData, HasCodec, ~RCMP_SYSTEM and AV_MS_TIMER::Update keep their bodies
// here (declared, not defined, in the header) so that rcmpbase and the player don't inline them.
#ifdef SKIP_ASM
#pragma implementation "movieplayer.h"
#endif
#include "common.h"
#include "movie/movieplayer.h"
#include "realtimer.h"

// The out-of-line copy of RCMP::CODEC inline destructor (see docs/decomp_workflow.md, "Inline copies").
INCLUDE_ASM("inline/movieplayer_42E278", _$_Q24RCMP5CODEC);

// RCMP::CODEC's type-info function (built with -frtti, see configure.py).
INCLUDE_ASM("inline/movieplayer_42E278", __tfQ24RCMP5CODEC);

INCLUDE_ASM("inline/movieplayer_42E278", GetCodecIData__Q24RCMP7DECODER);
#ifdef SKIP_ASM
RCMP::CODEC_IDATA* RCMP::DECODER::GetCodecIData()
{
    return &m_IData;
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", HasCodec__Q24RCMP7DECODER);
#ifdef SKIP_ASM
bool RCMP::DECODER::HasCodec()
{
    return m_codec != 0;
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", func_0042E308__Fv);
#ifdef SKIP_ASM
void func_0042E308() {}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __vn__Q24RCMP7DECODERUiPv);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new[](unsigned int size, void* ptr)
{
    return ptr;
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", func_0042E318__Fv);
#ifdef SKIP_ASM
void func_0042E318() {}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __nw__Q24RCMP7DECODERUiPv);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new(unsigned int size, void* ptr)
{
    return ptr;
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __vd__Q24RCMP7DECODERPv);
#ifdef SKIP_ASM
void RCMP::DECODER::operator delete[](void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __dl__Q24RCMP7DECODERPv);
#ifdef SKIP_ASM
void RCMP::DECODER::operator delete(void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __vn__Q24RCMP7DECODERUiPCciii);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new[](unsigned int size, const char* name, int align, int offset, int flags)
{
    return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __nw__Q24RCMP7DECODERUiPCciii);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new(unsigned int size, const char* name, int align, int offset, int flags)
{
    return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __vn__Q24RCMP7DECODERUi);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new[](unsigned int size)
{
    return RCMP::rcmp_sys.Alloc("", size, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir);
}
#endif

INCLUDE_ASM("inline/movieplayer_42E278", __nw__Q24RCMP7DECODERUi);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new(unsigned int size)
{
    return RCMP::rcmp_sys.Alloc("", size, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir);
}
#endif

// RCMP::DECODER's type-info function (built with -frtti, see configure.py).
INCLUDE_ASM("inline/movieplayer_42E278", __tfQ24RCMP7DECODER);

INCLUDE_ASM("inline/movieplayer_42E278", _$_Q24RCMP11RCMP_SYSTEM);
#ifdef SKIP_ASM
RCMP::RCMP_SYSTEM::~RCMP_SYSTEM() {}
#endif

// RCMP::RCMP_SYSTEM's type-info function (built with -frtti, see configure.py).
INCLUDE_ASM("inline/movieplayer_42E278", __tfQ24RCMP11RCMP_SYSTEM);

INCLUDE_ASM("inline/movieplayer_42E278", Update__Q24RCMP11AV_MS_TIMER);
#ifdef SKIP_ASM
// Adds the ticks since the last update, scaled by the speed, to the time.
void RCMP::AV_MS_TIMER::Update()
{
    unsigned int now = TIMER_gettick();
    if (m_Speed == 0x1000) {
        m_AccTime += (unsigned int)(now - m_OldTime);
    } else {
        m_AccTime += ((unsigned long)m_Speed * (now - m_OldTime)) >> 12;
    }
    m_OldTime = now;
}
#endif
