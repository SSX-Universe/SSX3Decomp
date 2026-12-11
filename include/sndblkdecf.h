#ifndef SNDBLKDECF_H
#define SNDBLKDECF_H

// The block decoders of the CODA codecs, decoding to floats: Snd::CEAXABLKDecf (EA-XA ADPCM) and Snd::CMTBLKDecf
// (MicroTalk). Class, member and parameter names from the PSP build's DWARF (SSX On Tour), the namespace from the
// NASCAR 2005 symbols.

namespace Snd {

struct EAXAVARSF {
    /* 0x00 */ int residual;          // decoded samples not handed out yet
    /* 0x04 */ int numsamples;        // samples left in the fed data
    /* 0x08 */ int sampledatasize;
    /* 0x0C */ float* presidue;       // the next of those samples
    /* 0x10 */ float xablockprev[2];
    /* 0x18 */ float xablock[30];
};

// The packet decodexac works on.
struct MXAPACKETF {
    /* 0x00 */ int numframes;
    /* 0x04 */ float sample1;
    /* 0x08 */ float sample2;
    /* 0x0C */ unsigned char* psrc;
    /* 0x10 */ float* pdst;
};

struct XAFSTATE {
    /* 0x0 */ float sample1;
    /* 0x4 */ float sample2;
};

// Size 0xA8.
class CEAXABLKDecf {
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* p);
    CEAXABLKDecf();
    int Feed(void* pSampleData, int sampleDataSize, int numSamples);
    int Decode(float** pDstBuf, int numSamples);
    XAFSTATE GetState();
    void SetState(XAFSTATE* pxas);

    /* 0x00 */ void (*decodexa)(MXAPACKETF* packet);
    /* 0x04 */ EAXAVARSF xav;
    /* 0x94 */ MXAPACKETF xap;
};

struct UTALKSTATE_CODA {
    /* 0x000 */ unsigned char* dataptr;  // the bit reader: the next byte
    /* 0x004 */ unsigned int shiftreg;   // its bit buffer
    /* 0x008 */ int bitcount;            // the bits in it
    /* 0x00C */ int mode;                // the reduced-bandwidth flag
    /* 0x010 */ int voicing_threshold;
    /* 0x014 */ float stepval[64];       // the fixed-gain table
    /* 0x114 */ float coeff[12];         // the reflection coefficients
    /* 0x144 */ float output[12];        // the filter history
    /* 0x174 */ float history[324];      // the adaptive codebook
    /* 0x684 */ float data[432];         // the decoded frame
};

struct MTFSTATE {
    /* 0x0 */ unsigned int shiftreg;
    /* 0x4 */ unsigned int bufframes;
    /* 0x8 */ int doWholeInit;
};

// Size 0xD68.
class CMTBLKDecf {
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* p);
    CMTBLKDecf();
    void initmut(unsigned char* data, UTALKSTATE_CODA* state, int doWholeInit);
    int Feed(void* pSampleData, int sampleDataSize, int numSamples);
    int Decode(float** pDstBuf, int numSamples);
    MTFSTATE GetState();
    void SetState(MTFSTATE* pstate, int ignoresamples);
    void SetCodecVersion(int codecversion);

    /* 0x000 */ UTALKSTATE_CODA mutstate;
    /* 0xD44 */ unsigned int mbufframes;   // samples of the decoded frame not handed out yet
    /* 0xD48 */ unsigned char* mpSrc;
    /* 0xD4C */ float* mpDst;
    /* 0xD50 */ short mRawframes;          // raw PCM samples patched over the frame (codec version 1)
    /* 0xD52 */ short mOffset;             // where in the frame they go
    /* 0xD54 */ int mRemainingSamples;
    /* 0xD58 */ int mSampleDataSize;
    /* 0xD5C */ int mdoWholeInit;
    /* 0xD60 */ int mHasPCMData;
    /* 0xD64 */ int mCodecVersion;
};

} // namespace Snd

// The CODA allocation hooks (set by CODASetNew and CODASetDelete).
extern void* (*codanewhook[])(unsigned int size);
extern void (*codadeletehook[])(void* p);

namespace Snd {
// The EA-XA block decoder (PSP names; C++ in the PSP map).
// Converts a raw 16-bit block (marked 0xEE) of the packet's data into samples.
void process_raw_block(MXAPACKETF* pxap);
// Decodes the packet's 15-byte EA-XA blocks (hand-written EE assembly).
void decodexac(MXAPACKETF* xap);

// The MicroTalk decoder (PSP names; C++ in the PSP map).
// Reads count bits from the MicroTalk bit reader.
unsigned int getbits(UTALKSTATE_CODA* state, int count);
// Drops count bits.
void discardbits(UTALKSTATE_CODA* state, int count);
// Reads the excitation of one subframe.
void readsamples(UTALKSTATE_CODA* state, int voiced, float* sample, int step);
// Interpolates every other sample.
void interpolate(float* sample);
// Converts the reflection coefficients into the synthesis filter's.
void reftolpc(float* ref, float* lpc);
// Runs the synthesis filter over count blocks of the frame from index.
void filter(UTALKSTATE_CODA* state, int index, int count);
// Decodes the next MicroTalk frame.
void decodemut(UTALKSTATE_CODA* state);
// The MicroTalk synthesis filter loop (hand-written FPU code; the PSP has it inside filter, so the name is a
// descriptive one and the namespace a guess).
void lpcsynthesis(int blockCount, const float* coefs, float* history, float* samples);

// Install the allocation hooks (PSP names: Snd::CODASetNew, Snd::CODASetDelete).
void CODASetNew(void* (*newfn)(unsigned int size, const char* name));
void CODASetDelete(void (*deletefn)(void* p));
} // namespace Snd

#endif /* SNDBLKDECF_H */
