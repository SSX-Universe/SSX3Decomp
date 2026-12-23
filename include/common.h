#ifndef COMMON_H
#define COMMON_H

// Just include the Splat header for now.
#include "include_asm.h"

typedef unsigned int uint;
typedef unsigned long ulong;
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long long          int64_t;

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;

// On the declaration of a variable that a -G0 library (realcore, the sound library) defines in .data: code built
// with the default -G8 would reach a small one through $gp, while retail's addresses it absolutely. Only the EE
// compiler has small data.
#ifdef __mips__
#define LIBRARY_DATA __attribute__((section(".data")))
#else
#define LIBRARY_DATA
#endif

#endif