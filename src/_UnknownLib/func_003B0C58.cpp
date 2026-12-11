#include "common.h"
#include "mpeg2dec.h"
#include "movie/ps2sonycodec.h"
#include "libmpeg.h"

extern char D_004953F0[]; // "RCMP::mpegbuff"
extern char D_00495400[]; // "RCMP::chunkbuff"

extern layer_data base;
extern layer_data* ld __attribute__((section(".data")));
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

int MpegCallback(void* mpeg, void* unused, void* player); // the decoder's no-data callback

INCLUDE_ASM("_UnknownLib/func_003B0C58", Init__23PS2_SONY_CODEC_INTERNALPQ24RCMP7DECODERPQ24RCMP5CHUNK);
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
