#include "common.h"
#include "movie/movieplayer.h"

// The library system object (NASCAR 2005 symbols), an RCMP::RCMP_SYSTEM that the static initialiser below
// constructs in place; declared with the callback view of its layout (movieplayer.h).
tRealMemFuncs RCMP::rcmp_sys;

INCLUDE_ASM("decoder/cmn/rcmpbase", __Q24RCMP11RCMP_SYSTEM);
#ifdef SKIP_ASM
RCMP::RCMP_SYSTEM::RCMP_SYSTEM()
{
    AllocMemFunc = 0;
    FreeMemFunc = 0;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", __Q24RCMP7DECODERPCQ24RCMP11CODEC_IDATA);
#ifdef SKIP_ASM
RCMP::DECODER::DECODER(const CODEC_IDATA* idata)
{
    m_IData = *idata;
    m_codec = 0;
    m_FirstChunk = 0;
}
#endif

// The deleting destructor inlines the operator (its own copy is out of line in RCMP::DECODER::operator delete).
inline void RCMP::DECODER::operator delete(void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}

INCLUDE_ASM("decoder/cmn/rcmpbase", _$_Q24RCMP7DECODER);
#ifdef SKIP_ASM
RCMP::DECODER::~DECODER()
{
    FreeChosenCodec();
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", ChooseCodec__Q24RCMP7DECODERPQ24RCMP5CODECPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
int RCMP::DECODER::ChooseCodec(CODEC* codec, CHUNK* chunk)
{
    m_codec = codec;
    m_FirstChunk = chunk;
    return codec->Init(this, chunk);
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", FreeChosenCodec__Q24RCMP7DECODER);
#ifdef SKIP_ASM
void RCMP::DECODER::FreeChosenCodec()
{
    if (m_codec != 0) {
        delete m_codec;
        m_codec = 0;
    }
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", GetCurrentFrameNumber__Q24RCMP7DECODER);
#ifdef SKIP_ASM
unsigned int RCMP::DECODER::GetCurrentFrameNumber()
{
    unsigned int frame;
    if (m_codec != 0) {
        frame = m_codec->GetCurrentFrameNumber();
    } else {
        frame = 0;
    }
    return frame;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", GetFrameRate__FPQ24RCMP7DECODER);
#ifdef SKIP_ASM
// Asks the decoder's codec for its frame rate (CODEC::GetFrameRate), 0 when there is none.
float GetFrameRate(RCMP::DECODER* decoder)
{
    float result;
    if (decoder->m_codec != 0) {
        result = decoder->m_codec->GetFrameRate();
    } else {
        result = 0.0f;
    }
    return result;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", GetFrame__Q24RCMP7DECODERUi);
#ifdef SKIP_ASM
// Reads the first chunk through the data callback if no codec has been chosen yet, then asks the codec for the frame.
RCMP::FRAME* RCMP::DECODER::GetFrame(unsigned int frameNumber)
{
    if (m_codec == 0) {
        if (m_FirstChunk == 0) {
            m_IData.m_GetDataFunc(this, m_IData.m_Streamer, &m_FirstChunk);
        }
    }
    FRAME* frame;
    if (m_codec != 0) {
        frame = m_codec->GetFrame(frameNumber);
    } else {
        frame = 0;
    }
    return frame;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", ReleaseFrame__Q24RCMP7DECODERPQ24RCMP5FRAME);
#ifdef SKIP_ASM
void RCMP::DECODER::ReleaseFrame(FRAME* Frame)
{
    m_codec->ReleaseFrame(Frame);
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", GetChunk__Q24RCMP7DECODER);
#ifdef SKIP_ASM
// Returns the chunk read ahead (and clears it), or asks the codec's data callback for the next one.
RCMP::CHUNK* RCMP::DECODER::GetChunk()
{
    CHUNK* chunk;
    if (m_FirstChunk != 0) {
        CHUNK* first = m_FirstChunk;
        m_FirstChunk = 0;
        chunk = first;
        return first;
    }
    m_IData.m_GetDataFunc(this, m_IData.m_Streamer, &chunk);
    return chunk;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", ReleaseChunk__Q24RCMP7DECODERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
void RCMP::DECODER::ReleaseChunk(CHUNK* chunk)
{
    m_IData.m_ReleaseDataFunc(this, m_IData.m_Streamer, chunk);
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", __Q24RCMP5CHUNK);
#ifdef SKIP_ASM
RCMP::CHUNK::CHUNK()
{
    m_DataToDecode = 0;
    m_DataToDecodeSize = 0;
    m_UserChunkData = 0;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", __Q24RCMP11CODEC_IDATA);
#ifdef SKIP_ASM
RCMP::CODEC_IDATA::CODEC_IDATA()
{
    m_Streamer = 0;
    m_MaxFramesOutstanding = 2;
    m_GetDataFunc = 0;
    m_ReleaseDataFunc = 0;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", __Q24RCMP11CODEC_IDATAPQ24RCMP8STREAMERPFPQ24RCMP7DECODERPQ24RCMP8STREAMERPPQ24RCMP5CHUNK_vPFPQ24RCMP7DECODERPQ24RCMP8STREAMERPQ24RCMP5CHUNK_vUi);
#ifdef SKIP_ASM
RCMP::CODEC_IDATA::CODEC_IDATA(STREAMER* streamer, GetDataFunc getData, ReleaseDataFunc releaseData,
                               unsigned int maxFramesOutstanding)
{
    m_MaxFramesOutstanding = maxFramesOutstanding;
    m_Streamer = streamer;
    m_GetDataFunc = getData;
    m_ReleaseDataFunc = releaseData;
}
#endif

INCLUDE_ASM("decoder/cmn/rcmpbase", func_003B0770__Fii);
#ifdef SKIP_ASM
// The compiler-generated static initialization and destruction of RCMP::rcmp_sys, run at priority 0xFFFF.
// The destructor is empty; redefined inline here so the static destruction inlines it as the original did.
inline RCMP::RCMP_SYSTEM::~RCMP_SYSTEM() {}
inline void* operator new(unsigned int, void* where) { return where; }

void func_003B0770(int initialize, int priority)
{
    if (priority == 0xFFFF) {
        if (initialize) {
            ::new (static_cast<void*>(&RCMP::rcmp_sys)) RCMP::RCMP_SYSTEM;
        } else {
            reinterpret_cast<RCMP::RCMP_SYSTEM*>(&RCMP::rcmp_sys)->RCMP::RCMP_SYSTEM::~RCMP_SYSTEM();
        }
    }
}
#endif

void func_003B0770(int flag, int mask);

INCLUDE_ASM("decoder/cmn/rcmpbase", func_003B07B8__Fv);
#ifdef SKIP_ASM
// Unnamed: calls func_003B0770 with the flag set and every mask bit.
void func_003B07B8()
{
    func_003B0770(1, 0xFFFF);
}
#endif

// Unnamed (see docs/unnamed_symbols.md): the movie library's helper that takes a flag and a mask.
void func_003B0770(int flag, int mask);

INCLUDE_ASM("decoder/cmn/rcmpbase", func_003B07D8__Fv);
#ifdef SKIP_ASM
// Unnamed: calls func_003B0770 with the flag cleared and every mask bit.
void func_003B07D8()
{
    func_003B0770(0, 0xFFFF);
}
#endif
