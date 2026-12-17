#include "common.h"
#include "snd.h"
#include <string.h>

INCLUDE_ASM("snd/mix/stretch", crossfade__FPfN20ii);
#ifdef SKIP_ASM
// Cross-fades a window of samples with itself shifted by shift frames, the splice of the time-stretcher (crossfade in
// DevvyDont's decomp; name kept func_): for a positive shift the weight runs from 1 down to 0 over the window, blending
// a[i] with a[i - shift] and, for the last shift frames, the next window b with a; a negative shift ramps the other way.
void crossfade(float* src1, float* src2, float* dest, int windowsize, int delta)
{
    float weight, step;
    int i;

    if (delta > 0) {
        step = -1.0f / windowsize;
        weight = 1.0f;
    } else {
        delta = -delta;
        step = 1.0f / windowsize;
        weight = 0.0f;
    }
    for (i = delta; i < windowsize; i++) {
        dest[i - delta] = weight * src1[i] + (1.0f - weight) * src1[i - delta];
        weight += step;
    }
    for (i = 0; i < delta; i++) {
        dest[windowsize - delta + i] = weight * src2[i] + (1.0f - weight) * src1[windowsize - delta + i];
        weight += step;
    }
}
#endif

INCLUDE_ASM("snd/mix/stretch", determineaction__FifPPUcPf);
#ifdef SKIP_ASM
// Picks between two candidate steps for a position n and a ratio t (name unknown). *data points at a byte stream
// whose first byte is a step size; *err is the running error. Returns the step chosen (0, +step or -step) and
// advances the stream.
int determineaction(int windowsize, float stretchratio, unsigned char** ppsideband, float* sampleerror)
{
    int step = **ppsideband + windowsize / 2;
    float x;
    float y;
    float ax;
    if (stretchratio < 1.0f) {
        x = ((float)windowsize + *sampleerror) - stretchratio * (float)windowsize;
        y = ((float)(2 * windowsize - step) + *sampleerror) - (stretchratio + stretchratio) * (float)windowsize;
        ax = x;
        if (x < 0.0f) {
            ax = -x;
        }
        if (ax < (y < 0.0f ? -y : y)) {
            *ppsideband = *ppsideband + 1;
            *sampleerror = x;
            return 0;
        }
        *ppsideband = *ppsideband + 2;
        *sampleerror = y;
        return -step;
    }
    x = ((float)windowsize + *sampleerror) - stretchratio * (float)windowsize;
    y = ((float)(windowsize + step) + *sampleerror) - stretchratio * (float)windowsize;
    ax = x;
    if (x < 0.0f) {
        ax = -x;
    }
    if (ax < (y < 0.0f ? -y : y)) {
        *ppsideband = *ppsideband + 1;
        *sampleerror = x;
        return 0;
    }
    *ppsideband = *ppsideband + 1;
    *sampleerror = y;
    return step;
}
#endif

INCLUDE_ASM("snd/mix/stretch", applyaction__FP16TIMESTRETCHSTATEPPfi);
#ifdef SKIP_ASM
// Applies the time-stretcher's action to the next window of input (applyaction in DevvyDont's decomp; name kept
// func_): with no shift the window is copied to the output buffer; a positive shift copies part of it and cross-fades
// the rest with the next window; a negative shift cross-fades and then copies the extra frames. Updates the input left,
// the output frames ready and the input cursor, and resets the pending-window count and the output read index.
void applyaction(TIMESTRETCHSTATE* ts, float** ppsampledata, int delta)
{
    char* prevBlock;
    char* nextBlock;
    if (ts->inputsamples > 0) {
        prevBlock = (char*)&ts->input[0];
        nextBlock = (char*)*ppsampledata;
    } else {
        prevBlock = (char*)*ppsampledata;
        nextBlock = prevBlock + ts->windowsize * 4;
    }
    if (delta == 0) {
        SNDI_memcpy(&ts->output[0], prevBlock, ts->windowsize * 4);
        ts->framesleft = ts->framesleft - ts->windowsize;
        ts->outputsamples = ts->windowsize;
        *ppsampledata = (float*)nextBlock;
    } else {
        if (delta > 0) {
            int deltaBytes = delta * 4;
            SNDI_memcpy(&ts->output[0], prevBlock, deltaBytes);
            crossfade((float*)prevBlock, (float*)nextBlock, &ts->output[delta], ts->windowsize, delta);
            ts->framesleft = ts->framesleft - ts->windowsize;
            ts->outputsamples = ts->windowsize + delta;
            *ppsampledata = (float*)nextBlock;
        } else {
            int blockLen, consumed, n;
            crossfade((float*)prevBlock, (float*)nextBlock, &ts->output[0], ts->windowsize, delta);
            blockLen = ts->windowsize;
            SNDI_memcpy(&ts->output[blockLen], nextBlock - delta * 4, (blockLen + delta) * 4);
            n = ts->windowsize;
            consumed = n * 2;
            ts->framesleft = ts->framesleft - consumed;
            ts->outputsamples = consumed + delta;
            *ppsampledata = (float*)(nextBlock + n * 4);
        }
    }
    ts->inputsamples = 0;
    ts->outputstart = 0;
}
#endif

INCLUDE_ASM("snd/mix/stretch", transferframes__FP16TIMESTRETCHSTATEPiPPf);
#ifdef SKIP_ASM
int transferframes(TIMESTRETCHSTATE* ts, int* poutputframes, float** ppoutputdata)
{
    int count = ts->outputsamples;
    if (count >= *poutputframes) {
        count = *poutputframes;
    }
    SNDI_memcpy(*ppoutputdata, &ts->output[ts->outputstart], count * 4);
    ts->outputstart += count;
    ts->outputsamples -= count;
    *poutputframes -= count;
    *ppoutputdata += count;
    return count;
}
#endif

INCLUDE_ASM("snd/mix/stretch", stretchframesneeded__FPvi);
#ifdef SKIP_ASM
// Works out, without producing anything, how many samples the next `wanted` output samples would take.
int stretchframesneeded(void* ptsstate, int outputframes)
{
    TIMESTRETCHSTATE* ts = (TIMESTRETCHSTATE*)ptsstate;
    unsigned char* data;
    float err;
    int total;
    int step;
    int available;
    int block;
    int used;
    if (ts->outputsamples < outputframes) {
        outputframes -= ts->outputsamples;
        data = ts->psideband;
        err = ts->sampleerror;
        total = 0;
        step = 0;
        available = ts->framesleft;
        while (outputframes > 0) {
            int limit = ts->windowsize;
            if (available < limit) break;
            step = 0;
            if (available >= ts->windowsize * 2) step = determineaction(ts->windowsize, ts->stretchratio, &data, &err);
            if (step >= 0) { block = ts->windowsize; used = block + step; } else { block = ts->windowsize * 2; used = block + step; }
            total += block;
            available -= block;
            if (used >= outputframes) outputframes = 0; else outputframes -= used;
        }
        if (step > 0) total += ts->windowsize;
        if (outputframes > 0) {
            if (available < outputframes) total += available; else total += outputframes;
        }
        if (ts->inputsamples < total) return total - ts->inputsamples;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/stretch", stretch__FPviPfT2);
#ifdef SKIP_ASM
// Produces time-scaled output frames from input frames at the ratio in the state (stretch in DevvyDont's decomp; name
// kept func_): hands out the frames that are ready, then while a window of input remains decides an action (when two
// windows are there), applies it and hands out again. A positive last shift keeps one window back; whatever is still
// wanted is copied straight from the input.
int stretch(void* ptsstate, int outputframes, float* psampledata, float* poutputdata)
{
    TIMESTRETCHSTATE* ts = (TIMESTRETCHSTATE*)ptsstate;
    int total = transferframes(ts, &outputframes, &poutputdata);
    int shift;
    if (outputframes == 0)
        return total;
    shift = 0;
    while (outputframes > 0) {
        int hi = ts->framesleft;
        int lo = ts->windowsize;
        if (hi < lo)
            break;
        shift = 0;
        if (ts->framesleft >= ts->windowsize * 2)
            shift = determineaction(ts->windowsize, ts->stretchratio, &ts->psideband, &ts->sampleerror);
        applyaction(ts, &psampledata, shift);
        total += transferframes(ts, &outputframes, &poutputdata);
    }
    if (shift > 0) {
        SNDI_memcpy(&ts->input[0], psampledata, ts->windowsize * 4);
        ts->inputsamples = ts->windowsize;
        psampledata += ts->windowsize;
    }
    if (outputframes > 0) {
        int n = ts->framesleft;
        if (n >= outputframes)
            n = outputframes;
        total += n;
        SNDI_memcpy(poutputdata, psampledata, n * 4);
        ts->framesleft -= n;
    }
    return total;
}
#endif

INCLUDE_ASM("snd/mix/stretch", SFILTER_timestretchsetratio__FP16TIMESTRETCHSTATEi);
#ifdef SKIP_ASM
// Sets the ratio from a 20.12 fixed point value (4096 = 1.0), clamped to 0.5 .. 2.0.
void SFILTER_timestretchsetratio(TIMESTRETCHSTATE* ptss, int timemult)
{
    ptss->stretchratio = (float)timemult * 0.000244140625f;
    if (ptss->stretchratio < 0.5) {
        ptss->stretchratio = 0.5f;
    } else if (ptss->stretchratio > 2.0) {
        ptss->stretchratio = 2.0f;
    }
}
#endif

INCLUDE_ASM("snd/mix/stretch", SFILTER_timestretch__FPviT0T0i);
#ifdef SKIP_ASM
// Time-stretches a voice's audio (SFILTER_timestretch in DevvyDont's decomp; name kept func_): works out the input it
// needs (stretchframesneeded), waits (returns 0) until the packet player holds that many frames for a packet-fed voice, pulls the
// input from the feeding node (passing on a result of 0 or less), stretches it (stretch) and zero-fills any shortfall.
// Returns n.
int SFILTER_timestretch(void* pstate, int n, void* psrc, void* pdst, int requester)
{
    TIMESTRETCHSTATE* ptss = (TIMESTRETCHSTATE*)pstate;
    float* srcBuffer = (float*)psrc;
    float* buf = (float*)pdst;
    int avail = stretchframesneeded(ptss, n);
    int framesDone;

    if (ptss->packetinstancehandle >= 0) {
        if (SNDPKTPLAY_framesoutstanding(ptss->packetinstancehandle) < avail) {
            return 0;
        }
    }
    if (avail > 0) {
        framesDone = ptss->sfn.pfnnext->filterfn(ptss->sfn.pfnnext, avail, buf, srcBuffer, ptss->sfn.requester);
        if (framesDone <= 0) {
            return framesDone;
        }
    }
    framesDone = stretch(ptss, n, srcBuffer, buf);
    if (framesDone < n) {
        float* tail = buf + framesDone;
        memset(tail, 0, (n - framesDone) * 4);
    }
    return n;
}
#endif

INCLUDE_ASM("snd/mix/stretch", SFILTER_timestretchinit__FP16TIMESTRETCHSTATEPUci);
#ifdef SKIP_ASM
// Sets up a reader over a data block: the header byte pair at +1 gives a size (doubled), the next four bytes
// a count.
int SFILTER_timestretchinit(TIMESTRETCHSTATE* ptss, unsigned char* psideband, int voice)
{
    ptss->sfn.filterfn = SFILTER_timestretch;
    ptss->sfn.restorefn = 0;
    if (voice >= 0) {
        ptss->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(voice));
    } else {
        ptss->packetinstancehandle = -1;
    }
    ptss->psideband = psideband + 6;
    ptss->stretchratio = 1.0f;
    ptss->sampleerror = 0;
    ptss->windowsize = psideband[1] << 1;
    ptss->framesleft = SNDI_getb(psideband + 2, 4);
    ptss->inputsamples = 0;
    ptss->outputsamples = 0;
    ptss->outputstart = 0;
    return 0;
}
#endif
