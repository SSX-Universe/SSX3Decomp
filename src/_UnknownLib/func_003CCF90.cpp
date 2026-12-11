#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CCF90", Decode__Q23Snd12CEAXABLKDecfPPfi);
#ifdef SKIP_ASM
// Decodes up to numSamples samples into *pDstBuf: first hands out the samples left over from the last block, then
// decodes whole 28-sample blocks straight into the output and finally one more block into xablock, keeping its unused
// samples as the residual. Returns the samples decoded.
int Snd::CEAXABLKDecf::Decode(float** pDstBuf, int numSamples)
{
    int done = 0;
    int toRead;
    int k;
    int i;
    int rem;
    float* dst;

    xap.pdst = *pDstBuf;
    if (xav.numsamples == 0) {
        return 0;
    }
    toRead = xav.numsamples;
    if (numSamples < toRead) {
        toRead = numSamples;
    }
    if (xav.residual != 0) {
        if (toRead < xav.residual) {
            k = toRead;
        } else {
            k = xav.residual;
        }
        for (i = 0; i < k; i++) {
            *xap.pdst = *xav.presidue;
            xap.pdst++;
            xav.presidue++;
        }
        toRead -= k;
        xav.numsamples -= k;
        xav.residual -= k;
        done = k;
    }
    i = toRead / 28 * 28;
    rem = toRead - i;
    xap.numframes = i;
    if (i > 0) {
        done += i;
        decodexac(&xap);
        xav.numsamples -= i;
    }
    if (rem > 0) {
        dst = xap.pdst;
        xap.numframes = rem;
        xap.pdst = &xav.xablock[2];
        decodexac(&xap);
        xav.numsamples -= rem;
        xav.presidue = xap.pdst + xap.numframes;
        xav.residual = -xap.numframes;
        xap.pdst -= 28;
        for (i = 0; i < rem; i++) {
            dst[i] = xap.pdst[i];
        }
        done += rem;
    }
    if (xav.numsamples <= 0) {
        xav.residual = 0;
    }
    return done;
}
#endif
