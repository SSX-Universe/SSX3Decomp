#ifndef MATH_H
#define MATH_H

// Minimal stand-in for the EE C library's <math.h> (newlib), until the SDK headers are added.

#ifdef __cplusplus
extern "C" {
#endif

float expf(float x);
float logf(float x);
double log(double x);
float sqrtf(float x);
float fabsf(float x);
float fmodf(float x, float y);
float tanf(float x);

#ifdef __cplusplus
}
#endif

#endif /* MATH_H */
