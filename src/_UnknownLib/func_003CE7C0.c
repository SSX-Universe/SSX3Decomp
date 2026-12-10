#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE7C0", func_003CE7C0);
#ifdef SKIP_ASM
// The FIR filter state (func_003CEBE8 runs it).
typedef struct {
    float Unknown00[48];    // the banded coefficient matrix
    float Unknown_C0[8];    // the last 8 input samples
    float Unknown_E0[5];    // the coefficients
    float Unknown_F4;       // the low cutoff
    float Unknown_F8;       // the high cutoff
    signed char Unknown_FC; // set when the matrix must be rebuilt
} tUnknownFir;

float SNDI_sin__Ff(float x);
float SNDI_cos__Ff(float x);

// Computes the 5 coefficients of a symmetric windowed-sinc FIR filter (calcFIRCoeffs in the DevvyDont decomp; name
// kept func_): type 2 is low-pass, 3 high-pass (cutoff clamped to 0.8, as for 4), 4 band-pass; Hamming window, divided
// by the kernel's absolute gain.
void func_003CE7C0(tUnknownFir* filter, int type)
{
    int order = 4;
    int i;
    float angle, sum;

    filter->Unknown_FC = 1;
    if ((unsigned)(type - 3) < 2 && filter->Unknown_F4 > 0.8f) {
        filter->Unknown_F4 = 0.8f;
    }
    switch (type) {
    case 2:
        filter->Unknown_E0[order] = filter->Unknown_F8;
        for (i = 1; i <= order; i++) {
            angle = (float)i * 3.1415927f;
            filter->Unknown_E0[order - i] = SNDI_sin__Ff(filter->Unknown_F8 * angle) / angle;
        }
        break;
    case 3:
        filter->Unknown_E0[order] = filter->Unknown_F4;
        for (i = 1; i <= order; i++) {
            angle = (float)i * 3.1415927f;
            filter->Unknown_E0[order - i] = SNDI_sin__Ff(filter->Unknown_F4 * angle) / angle;
        }
        break;
    case 4:
        filter->Unknown_E0[order] = filter->Unknown_F8 - filter->Unknown_F4;
        for (i = 1; i <= order; i++) {
            float sinVal;
            angle = (float)i * 3.1415927f;
            sinVal = SNDI_sin__Ff((filter->Unknown_F8 - filter->Unknown_F4) * 0.5f * angle);
            filter->Unknown_E0[order - i] =
                (sinVal + sinVal) * SNDI_cos__Ff((filter->Unknown_F8 + filter->Unknown_F4) * 0.5f * angle) / angle;
        }
        break;
    }
    angle = 0.7853982f;
    sum = 0.0f;
    for (i = 0; i <= order; i++) {
        if (type == 2 || type == 4) {
            float windowed = filter->Unknown_E0[i] * (0.54f - SNDI_cos__Ff(angle * (float)i) * 0.46f);
            filter->Unknown_E0[i] = windowed;
            sum += windowed;
        } else if (type == 3) {
            float windowed = filter->Unknown_E0[i] * -(0.54f - SNDI_cos__Ff(angle * (float)i) * 0.46f);
            filter->Unknown_E0[i] = windowed;
            if ((i & 1) == 0) {
                sum += windowed;
            } else {
                sum -= windowed;
            }
        }
    }
    if (type == 3) {
        sum += 1.0f;
        filter->Unknown_E0[order] += 1.0f;
    }
    if (order & 1) {
        sum = sum + sum;
    } else {
        sum = sum + sum - filter->Unknown_E0[order];
    }
    if (sum < 0.0f) {
        sum = -sum;
    }
    for (i = 0; i <= order; i++) {
        filter->Unknown_E0[i] /= sum;
    }
}
#endif
