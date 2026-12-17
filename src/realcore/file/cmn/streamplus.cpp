#include "common.h"
#include "movie/movieplayer.h"
#include "stream.h"
#include "synctask.h"

extern const char D_00495210[]; // the empty allocation name

inline void* operator new(unsigned int, void* ptr) { return ptr; }

static inline unsigned int ReadLittleEndian32(unsigned char* p)
{
    return (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
}

INCLUDE_ASM("realcore/file/cmn/streamplus", GetChunk__FPvPQ24RCMP7DECODERPPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// Fetches the next video chunk from the movie player's video stream (+0x30) for the decoder: blocks are taken with
// STREAM_get (running the sync tasks between tries) until one has a big-endian tag RCMP::PS2_SONY_CODEC_is_chunk_for_codec accepts; others go
// back with STREAM_release, and it gives up when the stream has ended. A match is wrapped in a new CHUNK (block, data
// after the 8-byte header, little-endian size at +4). If the decoder has no codec yet it creates the Sony codec and
// chooses it, freeing it again unless it reports the stream usable. (The kind-2 branch, data without the header, is
// never taken.)
void GetChunk(void* source, RCMP::DECODER* decoder, RCMP::CHUNK** out)
{
    int kind = 0;
    int videoStream = static_cast<RCMP::Ps2AvPlayer*>(source)->mVideoStream;
    *out = 0;
    for (;;) {
        unsigned char* block = STREAM_get(videoStream);
        SYNCTASK_run(0);
        if (block != 0) {
            unsigned int tag = (block[0] << 24) | (block[1] << 16) | (block[2] << 8) | block[3];
            if (RCMP::PS2_SONY_CODEC_is_chunk_for_codec(tag)) {
                kind = 3;
            }
            if (kind != 0) {
                RCMP::CHUNK* chunk = new (RCMP::rcmp_sys.Alloc(D_00495210, sizeof(RCMP::CHUNK), 0, 0,
                                                               RCMP::rcmp_sys.m_DefaultMemDir)) RCMP::CHUNK();
                *out = chunk;
                chunk->m_UserChunkData = reinterpret_cast<int>(block);
                if (kind == 2) {
                    unsigned int size = ReadLittleEndian32(block + 4);
                    chunk->m_DataToDecode = reinterpret_cast<int>(block);
                    chunk->m_DataToDecodeSize = size;
                } else {
                    unsigned int size = ReadLittleEndian32(block + 4);
                    chunk->m_DataToDecode = reinterpret_cast<int>(block + 8);
                    chunk->m_DataToDecodeSize = size;
                }
                if (decoder->m_codec != 0) {
                    return;
                }
                if (kind != 3) {
                    return;
                }
                if (decoder->ChooseCodec(RCMP::PS2_SONY_CODEC_create(), chunk) != 2) {
                    decoder->FreeChosenCodec();
                }
                return;
            }
            union {
                unsigned int tag;
                char text[8];
            } name;
            name.tag = tag;
            name.text[4] = 0;
            STREAM_release(videoStream, block);
        }
        if (STREAM_isendofstream(videoStream)) {
            return;
        }
    }
}
#endif

// The codec's get-data callback: asks the streamer's first member (GetChunk) for the next chunk.
void GetChunk(void* source, RCMP::DECODER* decoder, RCMP::CHUNK** chunk);

INCLUDE_ASM("realcore/file/cmn/streamplus", GetChunkCallback__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// A CODEC_IDATA get-data callback.
void GetChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK** chunk)
{
    GetChunk(*reinterpret_cast<void**>(streamer), decoder, chunk);
}
#endif

INCLUDE_ASM("realcore/file/cmn/streamplus", ReleaseChunk__FPvPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// Releases a chunk the codec has finished with: hands it back to the stream, then frees it through the movie
// library memory callbacks (the first member of the streamer is the stream handle).
void ReleaseChunk(void* streamer, RCMP::CHUNK* chunk)
{
    STREAM_release(*reinterpret_cast<int*>(reinterpret_cast<char*>(streamer) + 0x30), reinterpret_cast<void*>(chunk->m_UserChunkData));
    if (chunk) {
        RCMP::rcmp_sys.Free(chunk);
    }
}
#endif

#include "movie/movieplayer.h"

// Releases a chunk the codec has finished with (ReleaseChunk: STREAM_release, then frees it through the movie
// library memory callbacks).
void ReleaseChunk(void* streamer, RCMP::CHUNK* chunk);

INCLUDE_ASM("realcore/file/cmn/streamplus", ReleaseChunkCallback__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// A CODEC_IDATA release callback (GetFirstFrame passes it to the CODEC_IDATA constructor). The streamer's first
// member is what ReleaseChunk wants.
void ReleaseChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK* chunk)
{
    ReleaseChunk(*reinterpret_cast<void**>(streamer), chunk);
}
#endif
