#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCF90", func_003CCF90);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Pending;   // frames left over from the last block
    int Remaining; // frames left in the data
    int Unknown0C;
    float* Read;   // the next leftover frame
    char Unknown14[0x10];
    float Buffer[28];
    int Count;     // frames the next decode produces
    int Unknown98[3];
    float* Out;
} tUnknownEaxaDecoder;

void func_003CCA08(int* count); // decodes blocks (decodexac)

// Decodes up to n frames of an EA-XA decoder's data into a float buffer (CEAXABLKDecf_Decode in DevvyDont's decomp;
// name kept func_): first hands out the leftover frames, then decodes whole 28-frame blocks straight into the output
// and finally one more block into the internal buffer, keeping its unused frames pending. Returns the frames decoded.
int func_003CCF90(tUnknownEaxaDecoder* decoder, float** pout, int n)
{
    int done = 0;
    int toRead;
    int k;
    int i;
    int rem;
    float* dst;

    decoder->Out = *pout;
    if (decoder->Remaining == 0) {
        return 0;
    }
    toRead = decoder->Remaining;
    if (n < toRead) {
        toRead = n;
    }
    if (decoder->Pending != 0) {
        if (toRead < decoder->Pending) {
            k = toRead;
        } else {
            k = decoder->Pending;
        }
        for (i = 0; i < k; i++) {
            *decoder->Out = *decoder->Read;
            decoder->Out++;
            decoder->Read++;
        }
        toRead -= k;
        decoder->Remaining -= k;
        decoder->Pending -= k;
        done = k;
    }
    i = toRead / 28 * 28;
    rem = toRead - i;
    decoder->Count = i;
    if (i > 0) {
        done += i;
        func_003CCA08(&decoder->Count);
        decoder->Remaining -= i;
    }
    if (rem > 0) {
        dst = decoder->Out;
        decoder->Count = rem;
        decoder->Out = decoder->Buffer;
        func_003CCA08(&decoder->Count);
        decoder->Remaining -= rem;
        decoder->Read = decoder->Out + decoder->Count;
        decoder->Pending = -decoder->Count;
        decoder->Out -= 28;
        for (i = 0; i < rem; i++) {
            dst[i] = decoder->Out[i];
        }
        done += rem;
    }
    if (decoder->Remaining <= 0) {
        decoder->Pending = 0;
    }
    return done;
}
#endif
