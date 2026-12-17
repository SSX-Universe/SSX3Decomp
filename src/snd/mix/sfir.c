#include "common.h"

INCLUDE_ASM("snd/mix/sfir", calcFIRCoeffs);
#ifdef SKIP_ASM
// The FIR filter state (SNDI_fir8 runs it). The fields from history on have the PSP SNDFIRSTATE names; the PS2
// state has the matrix before them and a flag after.
typedef struct {
    float Unknown00[48];    // the banded coefficient matrix
    float history[8];       // the last 8 input samples
    float coef[5];          // the coefficients
    float cutLow;           // the low cutoff
    float cutHigh;          // the high cutoff
    signed char Unknown_FC; // set when the matrix must be rebuilt
} tFir;

float SNDI_sin__Ff(float x);
float SNDI_cos__Ff(float x);

// Computes the 5 coefficients of a symmetric windowed-sinc FIR filter (calcFIRCoeffs in the DevvyDont decomp; name
// kept func_): type 2 is low-pass, 3 high-pass (cutoff clamped to 0.8, as for 4), 4 band-pass; Hamming window, divided
// by the kernel's absolute gain.
void calcFIRCoeffs(tFir* filter, int type)
{
    int order = 4;
    int i;
    float angle, sum;

    filter->Unknown_FC = 1;
    if ((unsigned)(type - 3) < 2 && filter->cutLow > 0.8f) {
        filter->cutLow = 0.8f;
    }
    switch (type) {
    case 2:
        filter->coef[order] = filter->cutHigh;
        for (i = 1; i <= order; i++) {
            angle = (float)i * 3.1415927f;
            filter->coef[order - i] = SNDI_sin__Ff(filter->cutHigh * angle) / angle;
        }
        break;
    case 3:
        filter->coef[order] = filter->cutLow;
        for (i = 1; i <= order; i++) {
            angle = (float)i * 3.1415927f;
            filter->coef[order - i] = SNDI_sin__Ff(filter->cutLow * angle) / angle;
        }
        break;
    case 4:
        filter->coef[order] = filter->cutHigh - filter->cutLow;
        for (i = 1; i <= order; i++) {
            float sinVal;
            angle = (float)i * 3.1415927f;
            sinVal = SNDI_sin__Ff((filter->cutHigh - filter->cutLow) * 0.5f * angle);
            filter->coef[order - i] =
                (sinVal + sinVal) * SNDI_cos__Ff((filter->cutHigh + filter->cutLow) * 0.5f * angle) / angle;
        }
        break;
    }
    angle = 0.7853982f;
    sum = 0.0f;
    for (i = 0; i <= order; i++) {
        if (type == 2 || type == 4) {
            float windowed = filter->coef[i] * (0.54f - SNDI_cos__Ff(angle * (float)i) * 0.46f);
            filter->coef[i] = windowed;
            sum += windowed;
        } else if (type == 3) {
            float windowed = filter->coef[i] * -(0.54f - SNDI_cos__Ff(angle * (float)i) * 0.46f);
            filter->coef[i] = windowed;
            if ((i & 1) == 0) {
                sum += windowed;
            } else {
                sum -= windowed;
            }
        }
    }
    if (type == 3) {
        sum += 1.0f;
        filter->coef[order] += 1.0f;
    }
    if (order & 1) {
        sum = sum + sum;
    } else {
        sum = sum + sum - filter->coef[order];
    }
    if (sum < 0.0f) {
        sum = -sum;
    }
    for (i = 0; i <= order; i++) {
        filter->coef[i] /= sum;
    }
}
#endif
