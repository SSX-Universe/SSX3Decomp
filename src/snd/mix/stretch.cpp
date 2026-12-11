#include "common.h"
#include "snd.h"
#include <string.h>

INCLUDE_ASM("snd/mix/stretch", crossfade__FPfN20ii);
#ifdef SKIP_ASM
// Cross-fades a window of samples with itself shifted by shift frames, the splice of the time-stretcher (crossfade in
// DevvyDont's decomp; name kept func_): for a positive shift the weight runs from 1 down to 0 over the window, blending
// a[i] with a[i - shift] and, for the last shift frames, the next window b with a; a negative shift ramps the other way.
void crossfade(float* a, float* b, float* out, int n, int shift)
{
    float weight, step;
    int i;

    if (shift > 0) {
        step = -1.0f / n;
        weight = 1.0f;
    } else {
        shift = -shift;
        step = 1.0f / n;
        weight = 0.0f;
    }
    for (i = shift; i < n; i++) {
        out[i - shift] = weight * a[i] + (1.0f - weight) * a[i - shift];
        weight += step;
    }
    for (i = 0; i < shift; i++) {
        out[n - shift + i] = weight * b[i] + (1.0f - weight) * a[n - shift + i];
        weight += step;
    }
}
#endif

INCLUDE_ASM("snd/mix/stretch", determineaction__FifPPUcPf);
#ifdef SKIP_ASM
// Picks between two candidate steps for a position n and a ratio t (name unknown). *data points at a byte stream
// whose first byte is a step size; *err is the running error. Returns the step chosen (0, +step or -step) and
// advances the stream.
int determineaction(int n, float t, unsigned char** data, float* err)
{
    int step = **data + n / 2;
    float x;
    float y;
    float ax;
    if (t < 1.0f) {
        x = ((float)n + *err) - t * (float)n;
        y = ((float)(2 * n - step) + *err) - (t + t) * (float)n;
        ax = x;
        if (x < 0.0f) {
            ax = -x;
        }
        if (ax < (y < 0.0f ? -y : y)) {
            *data = *data + 1;
            *err = x;
            return 0;
        }
        *data = *data + 2;
        *err = y;
        return -step;
    }
    x = ((float)n + *err) - t * (float)n;
    y = ((float)(n + step) + *err) - t * (float)n;
    ax = x;
    if (x < 0.0f) {
        ax = -x;
    }
    if (ax < (y < 0.0f ? -y : y)) {
        *data = *data + 1;
        *err = x;
        return 0;
    }
    *data = *data + 1;
    *err = y;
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
        func_003C51E8(&ts->output[0], prevBlock, ts->windowsize * 4);
        ts->framesleft = ts->framesleft - ts->windowsize;
        ts->outputsamples = ts->windowsize;
        *ppsampledata = (float*)nextBlock;
    } else {
        if (delta > 0) {
            int deltaBytes = delta * 4;
            func_003C51E8(&ts->output[0], prevBlock, deltaBytes);
            crossfade((float*)prevBlock, (float*)nextBlock, &ts->output[delta], ts->windowsize, delta);
            ts->framesleft = ts->framesleft - ts->windowsize;
            ts->outputsamples = ts->windowsize + delta;
            *ppsampledata = (float*)nextBlock;
        } else {
            int blockLen, consumed, n;
            crossfade((float*)prevBlock, (float*)nextBlock, &ts->output[0], ts->windowsize, delta);
            blockLen = ts->windowsize;
            func_003C51E8(&ts->output[blockLen], nextBlock - delta * 4, (blockLen + delta) * 4);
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
    func_003C51E8(*ppoutputdata, &ts->output[ts->outputstart], count * 4);
    ts->outputstart += count;
    ts->outputsamples -= count;
    *poutputframes -= count;
    *ppoutputdata += count;
    return count;
}
#endif

INCLUDE_ASM("snd/mix/stretch", stretchframesneeded__FPvi);
#ifdef SKIP_ASM
typedef struct {
    unsigned char* Data;
    float Error;
} tCursor;


// Works out, without producing anything, how many samples the next `wanted` output samples would take
// (stretchframesneeded in DevvyDont's decomp; name kept func_). 86.3%: see docs/problematic_functions.md.
int stretchframesneeded(void* pstate, int wanted)
{
    TIMESTRETCHSTATE* ts = (TIMESTRETCHSTATE*)pstate;
    tCursor cursor;
    int total;
    int step;
    int available;
    int used;
    int block;
    int limit;
    if (ts->outputsamples < wanted) {
        wanted -= ts->outputsamples;
        cursor.Data = ts->psideband;
        cursor.Error = ts->sampleerror;
        total = 0;
        step = 0;
        available = ts->framesleft;
        if (wanted > 0 && available >= ts->windowsize) {
            do {
                step = 0;
                if (available >= ts->windowsize * 2) {
                    step = determineaction(ts->windowsize, ts->stretchratio, &cursor.Data, &cursor.Error);
                }
                if (step >= 0) {
                    block = ts->windowsize;
                    used = block + step;
                    limit = block;
                } else {
                    limit = ts->windowsize;
                    block = limit * 2;
                    used = block + step;
                }
                total += block;
                available -= block;
                if (used >= wanted) {
                    wanted = 0;
                } else {
                    wanted -= used;
                }
            } while (wanted > 0 && available >= limit);
        }
        if (step > 0) {
            total += ts->windowsize;
        }
        if (wanted > 0) {
            if (available < wanted) {
                total += available;
            } else {
                total += wanted;
            }
        }
        if (ts->inputsamples < total) {
            return total - ts->inputsamples;
        }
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
int stretch(void* pstate, int cnt, float* buf, float* dst)
{
    TIMESTRETCHSTATE* ts = (TIMESTRETCHSTATE*)pstate;
    int total = transferframes(ts, &cnt, &dst);
    int shift;
    if (cnt == 0)
        return total;
    shift = 0;
    while (cnt > 0) {
        int hi = ts->framesleft;
        int lo = ts->windowsize;
        if (hi < lo)
            break;
        shift = 0;
        if (ts->framesleft >= ts->windowsize * 2)
            shift = determineaction(ts->windowsize, ts->stretchratio, &ts->psideband, &ts->sampleerror);
        applyaction(ts, &buf, shift);
        total += transferframes(ts, &cnt, &dst);
    }
    if (shift > 0) {
        func_003C51E8(&ts->input[0], buf, ts->windowsize * 4);
        ts->inputsamples = ts->windowsize;
        buf += ts->windowsize;
    }
    if (cnt > 0) {
        int n = ts->framesleft;
        if (n >= cnt)
            n = cnt;
        total += n;
        func_003C51E8(dst, buf, n * 4);
        ts->framesleft -= n;
    }
    return total;
}
#endif

INCLUDE_ASM("snd/mix/stretch", SFILTER_timestretchsetratio__FP16TIMESTRETCHSTATEi);
#ifdef SKIP_ASM
// Sets the ratio from a 20.12 fixed point value (4096 = 1.0), clamped to 0.5 .. 2.0.
void SFILTER_timestretchsetratio(TIMESTRETCHSTATE* ptss, int fixed)
{
    ptss->stretchratio = (float)fixed * 0.000244140625f;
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
