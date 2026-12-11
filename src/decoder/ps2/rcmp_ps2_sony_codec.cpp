#include "common.h"
#include "movie/ps2sonycodec.h"
#include "realmem.h"
#include "shape.h"
#include "libmpeg.h"
#include "mpeg2dec.h"

void* SHAPE_create(int width, int height, int bpc, int clutBpc, int levels, int flags, int extraSize1, int extraSize2);

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", __Q24RCMP12Ps2SonyFrameUiUi);
#ifdef SKIP_ASM
// Makes the frame's image: a 32 bit shape of the given size, tagged and cleared.
RCMP::Ps2SonyFrame::Ps2SonyFrame(unsigned int width, unsigned int height)
{
    m_FrameType = 2;
    mReferenceCount = 0;
    m_Shp = static_cast<SHAPE*>(SHAPE_create(width, height, 0x20, 0, 0, RCMP::rcmp_sys.Unknown8, 0, 0xF0));
    char* tag = static_cast<char*>(SHAPE_findblock69(m_Shp));
    tag[4] = 0x32;
    tag[5] = 0x34;
    tag[6] = 0x30;
    int size = (((width >> 4) * height) >> 4) << 10;
    MEM_fill(const_cast<void*>(INLINESHAPE_data(m_Shp)), 0, size);
    *reinterpret_cast<unsigned char*>(m_Shp) = 5; // the pixel type byte
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", DestroyFrame__FPvi);
#ifdef SKIP_ASM
// The frame's destructor (the PSP's ~PspSonyFrame): destroys the image, poisons the node (both links 7, as
// ~DLNode) and frees the frame itself when the delete flag is set.
void DestroyFrame(void* frame, int flags)
{
    RCMP::Ps2SonyFrame* self = static_cast<RCMP::Ps2SonyFrame*>(frame);
    if (self->m_Shp) {
        SHAPE_destroy(self->m_Shp);
        self->m_Shp = 0;
    }
    self->mNode.Next = reinterpret_cast<RCON::DLNode*>(7);
    self->mNode.Prev = reinterpret_cast<RCON::DLNode*>(7);
    if (flags & 1) {
        RCMP::rcmp_sys.Free(self);
    }
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", __23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 56.50%: same behaviour, see docs/problematic_functions.md. Retail keeps every store of the inlined list
// constructors, including the poison values and the second self-link; ours drops the dead ones.
// Starts with both frame lists empty and neither buffer allocated.
PS2_SONY_CODEC_INTERNAL::PS2_SONY_CODEC_INTERNAL()
{
    mMpegBuffer = 0;
    mChunkBuffer = 0;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", _$_23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 94.17%: same behaviour (see docs/problematic_functions.md).
// Frees its buffers and destroys every frame in its two lists (the frames' nodes sit at 0x8).
PS2_SONY_CODEC_INTERNAL::~PS2_SONY_CODEC_INTERNAL()
{
    if (mMpegBuffer) {
        RCMP::rcmp_sys.Free(mMpegBuffer);
        mMpegBuffer = 0;
    }
    if (mChunkBuffer) {
        RCMP::rcmp_sys.Free(mChunkBuffer);
        mChunkBuffer = 0;
    }
    while (!mUsedFrames.IsEmpty()) {
        RCMP::Ps2SonyFrame* frame = RCMP::Ps2SonyFrame::FromNode(mUsedFrames.mHead.Next->Remove());
        if (frame) {
            DestroyFrame(frame, 3);
        }
    }
    while (!mFreeFrames.IsEmpty()) {
        RCMP::Ps2SonyFrame* frame = RCMP::Ps2SonyFrame::FromNode(mFreeFrames.mHead.Next->Remove());
        if (frame) {
            DestroyFrame(frame, 3);
        }
    }
}
#endif

// The MPEG bitstream callback pair: this one forwards to FeedMpegData (feeds the decoder's next chunk to the
// MPEG library) with the arguments rotated, and reports success.
void FeedMpegData(void* player, void* mpeg, void* unused);

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", MpegCallback__FPvN20);
#ifdef SKIP_ASM
int MpegCallback(void* mpeg, void* unused, void* player)
{
    FeedMpegData(player, mpeg, unused);
    return 1;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", FeedMpegData__FPvN20);
#ifdef SKIP_ASM
// The MPEG library's input callback (PS2_SONY_CODEC_INTERNAL::feedChunk in DevvyDont's decomp; name kept func_):
// copies the next input chunk into the codec's uncached chunk buffer, zero-padded to the next 16 bytes plus 16, or
// writes four MPEG sequence end codes when there is none, hands the chunk back and passes the buffer on.
void FeedMpegData(void* codec, void* mpeg, void*)
{
    PS2_SONY_CODEC_INTERNAL* self = static_cast<PS2_SONY_CODEC_INTERNAL*>(codec);
    void* data = 0;
    RCMP::CHUNK* chunk = self->mDecoder->GetChunk();
    if (chunk != 0) {
        data = reinterpret_cast<void*>(chunk->Unknown4);
    }
    int total;
    int i;
    if (data != 0) {
        i = chunk->Unknown8;
        total = (i + 7) & ~0xF;
        i -= 8;
        MEM_copy(self->mChunkBufferUncached, data, i);
        for (; i < total + 0x10; i += 4) {
            *reinterpret_cast<int*>(self->mChunkBufferUncached + i) = 0;
        }
    } else {
        total = 0x10;
        for (i = 0; i < 0x10; i += 4) {
            *reinterpret_cast<int*>(self->mChunkBufferUncached + i) = 0xB7010000;
        }
    }
    if (chunk != 0) {
        self->mDecoder->ReleaseChunk(chunk);
    }
    self->mChunksFed++;
    sceMpegAddBs(mpeg, self->mChunkBuffer, total);
}
#endif

extern char D_004953F0[]; // "RCMP::mpegbuff"
extern char D_00495400[]; // "RCMP::chunkbuff"

extern int Coded_Picture_Width __attribute__((section(".data"))); // the coded width and height, and half of each
extern int Coded_Picture_Height __attribute__((section(".data")));
extern int Chroma_Width __attribute__((section(".data")));
extern int Chroma_Height __attribute__((section(".data")));
extern int horizontal_size __attribute__((section(".data"))); // the picture's width and height
extern int vertical_size __attribute__((section(".data")));
extern int mb_width __attribute__((section(".data"))); // the width and height in macroblocks
extern int mb_height __attribute__((section(".data")));
extern int progressive_sequence __attribute__((section(".data"))); // progressive sequence
extern int matrix_coefficients __attribute__((section(".data")));
extern int picture_structure __attribute__((section(".data"))); // picture structure
extern int frame_pred_frame_dct __attribute__((section(".data")));
extern int progressive_frame __attribute__((section(".data")));

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", Init__23PS2_SONY_CODEC_INTERNALPQ24RCMP7DECODERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// 99.90%: two registers swapped (see docs/problematic_functions.md).
// Reads the stream headers from the first chunk, sizes and allocates the frames and buffers and sets the MPEG
// decoder up. Returns 2 (usable).
int PS2_SONY_CODEC_INTERNAL::Init(RCMP::DECODER* decoder, RCMP::CHUNK* chunk)
{
    mDecoder = decoder;
    mCurrentFrameNumber = 0;
    mChunksFed = 0;
    if (mMpegBuffer) {
        RCMP::rcmp_sys.Free(mMpegBuffer);
        mMpegBuffer = 0;
    }
    if (mChunkBuffer) {
        RCMP::rcmp_sys.Free(mChunkBuffer);
        mChunkBuffer = 0;
    }
    Unknown04 = 1;
    int data = chunk->Unknown4;
    ld = &base;
    Initialize_Buffer(data);
    Get_Hdr();
    int mpeg2 = base.MPEG2_Flag;
    if (mpeg2 == 0) {
        progressive_sequence = 1;
        progressive_frame = 1;
        picture_structure = 3;
        frame_pred_frame_dct = 1;
        matrix_coefficients = 5;
    }
    mb_width = (horizontal_size + 15) / 16;
    mb_height = (mpeg2 != 0 && progressive_sequence == 0) ? (vertical_size + 31) / 32 * 2 : (vertical_size + 15) / 16;
    int w = mb_width * 16;
    Coded_Picture_Width = w;
    mWidth = w;
    int h = mb_height * 16;
    Coded_Picture_Height = h;
    mHeight = h;
    Chroma_Width = w >> 1;
    Chroma_Height = h >> 1;
    int n = mDecoder->m_IData.m_MaxFramesOutstanding;
    for (int i = 0; i < n; i++) {
        CreateFrame(mWidth, mHeight);
    }
    mMpegBuffer = RCMP::rcmp_sys.Alloc(D_004953F0, mWidth * mHeight * 9 / 2 + 5996, 0, 0, RCMP::rcmp_sys.Unknown8 | 0x400);
    mChunkBuffer = (char*)RCMP::rcmp_sys.Alloc(D_00495400, 0x32000, 0, 0, RCMP::rcmp_sys.Unknown8 | 0x400);
    mChunkBufferUncached = (char*)(((unsigned int)mChunkBuffer & 0x0FFFFFFF) | 0x30000000);
    sceMpegInit();
    sceMpegCreate(mMpeg, mMpegBuffer, mWidth * mHeight * 9 / 2 + 5996);
    func_00402C08(mMpeg, 1, MpegCallback, this);
    return 2;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", GetCurrentFrameNumber__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
unsigned int PS2_SONY_CODEC_INTERNAL::GetCurrentFrameNumber() {
    return mCurrentFrameNumber;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", GetFrameRate__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
extern float frame_rate;

float PS2_SONY_CODEC_INTERNAL::GetFrameRate() {
    return frame_rate;
}
#endif

// The frame's shape header: flags at 0xC, data offset at 0x10.
struct tFrameShapeHeader {
    char Unknown00[0xC];
    unsigned int flags; // 0x1000: the pixel data lies dataoffset bytes from the header
    int dataoffset;
};

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", DecodeFrame__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// Decodes the next picture into a free frame and returns it (DevvyDont's PS2_SONY_CODEC_INTERNAL::DecodeFrame).
// Does not check for an empty free list.
RCMP::FRAME* PS2_SONY_CODEC_INTERNAL::DecodeFrame()
{
    RCMP::FRAME* frame = reinterpret_cast<RCMP::FRAME*>(AllocFrame(this));
    tFrameShapeHeader* shp = reinterpret_cast<tFrameShapeHeader*>(frame->m_Shp);
    char* data;
    if (shp->flags & 0x1000) {
        data = reinterpret_cast<char*>(shp) + shp->dataoffset;
    } else {
        data = reinterpret_cast<char*>(&shp->dataoffset);
    }
    sceMpegGetPicture(mMpeg, data, mWidth / 16 * mHeight / 16);
    mCurrentFrameNumber += 1;
    return frame;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", GetFrame__23PS2_SONY_CODEC_INTERNALUi);
#ifdef SKIP_ASM
// Decodes pictures until the frame number reaches the goal and returns the last one (0 at the end of the stream).
// Each pass first releases the picture decoded by the previous one. PSP: PspSonyCodec::GetFrame.
RCMP::FRAME* PS2_SONY_CODEC_INTERNAL::GetFrame(unsigned int goalFrame)
{
    RCMP::FRAME* item = 0;
    do {
        if (item != 0) {
            ReleaseFrame(item);
        }
        if (sceMpegIsEnd(mMpeg) != 0) {
            return 0;
        }
        item = DecodeFrame();
    } while (mCurrentFrameNumber < goalFrame);
    return item;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", AllocFrame__FP23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// Moves the first frame of the free list to the used list and returns it with one reference, or 0 if none is free.
RCMP::Ps2SonyFrame* AllocFrame(PS2_SONY_CODEC_INTERNAL* self)
{
    RCON::DLNode* n = self->mFreeFrames.mHead.Next;
    if (n != &self->mFreeFrames.mHead) {
        RCON::TDLList* used = &self->mUsedFrames;
        n->Remove();
        RCMP::Ps2SonyFrame* item = RCMP::Ps2SonyFrame::FromNode(n);
        used->AddTail(item ? &item->mNode : 0);
        item->mReferenceCount = 1;
        return item;
    }
    return 0;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", ReleaseFrame__23PS2_SONY_CODEC_INTERNALPQ24RCMP5FRAME);
#ifdef SKIP_ASM
// 71.83%: same behaviour (see docs/problematic_functions.md).
// Drops a reference to a frame; when none are left the frame leaves its list (DLNode::Remove, inlined) and goes on the
// tail of the free list (DLList::AddTail, inlined). PSP: PspSonyCodec::ReleaseFrame.
void PS2_SONY_CODEC_INTERNAL::ReleaseFrame(RCMP::FRAME* frame)
{
    RCMP::Ps2SonyFrame* f = reinterpret_cast<RCMP::Ps2SonyFrame*>(frame);
    f->mReferenceCount--;
    if (f->mReferenceCount <= 0) {
        RCON::DLNode* node = &f->mNode;
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
        node->Next = reinterpret_cast<RCON::DLNode*>(0xB);
        node->Prev = reinterpret_cast<RCON::DLNode*>(0xB);

        RCON::DLNode* tail = mFreeFrames.mHead.Prev;
        RCON::DLNode* added = f ? &f->mNode : 0;
        tail->Next = added;
        mFreeFrames.mHead.Prev = added;
        added->Next = &mFreeFrames.mHead;
        added->Prev = tail;
    }
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", PS2_SONY_CODEC_create__4RCMPv);
#ifdef SKIP_ASM
// Allocates 0x80 bytes through the movie library's memory hooks and constructs the codec in them.
RCMP::CODEC* RCMP::PS2_SONY_CODEC_create()
{
    return (CODEC*)new (RCMP::rcmp_sys.Alloc(D_004953E8, 0x80, 0, 0, RCMP::rcmp_sys.Unknown8)) PS2_SONY_CODEC_INTERNAL;
}
#endif

INCLUDE_ASM("decoder/ps2/rcmp_ps2_sony_codec", Error__FPc);
#ifdef SKIP_ASM
// The MPEG-2 decoder's fatal error report (mpeg2decode name); retail compiles it out.
void Error(char* text) {}
#endif

INCLUDE_RODATA("decoder/ps2/rcmp_ps2_sony_codec", D_004953F0);

INCLUDE_RODATA("decoder/ps2/rcmp_ps2_sony_codec", D_00495400);

INCLUDE_RODATA("decoder/ps2/rcmp_ps2_sony_codec", D_00495410);

INCLUDE_RODATA("decoder/ps2/rcmp_ps2_sony_codec", D_00495420);

