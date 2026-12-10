#include "common.h"

INCLUDE_ASM("_Unknown/func_0032B468", func_0032B468__FPUcT0ii);
#ifdef SKIP_ASM
#include "realmem.h"

// Run-length encodes len bytes of in into out (no source name; DevvyDont: sphTreeRLE, the encoder for the sphere
// tree data, which nothing calls). Literal blocks are a count byte -n and n bytes, runs of at least max(2, minRun)
// bytes are n - 1 and the byte, both at most 0x7F long; a 0 ends the data. Returns the bytes written.
int func_0032B468(unsigned char* start, unsigned char* in, int len, int minRun)
{
    unsigned char* out = start;
    unsigned char* end = in + len;
    int one = 1;
    int min = 2;
    if (one < minRun) {
        min = minRun;
    }
    while (in < end) {
        unsigned char* cursor = in;
        int run = 0;
        int lit = 0;
        unsigned char* runEnd;
        while (run == 0 && lit < 0x7F && cursor < end) {
            unsigned char runByte = *cursor;
            run = 1;
            runEnd = cursor + 1;
            if (runByte == cursor[1] && runEnd < end) {
                do {
                    runEnd++;
                    run++;
                } while (runByte == *runEnd && runEnd < end && run < 0x7F);
            }
            if (runEnd == end && run > 1) {
                run--;
                runEnd = end - 1;
            }
            if (run < min) {
                lit += run;
                run = 0;
                cursor = runEnd;
            }
        }
        if (lit > 0x7F) {
            lit = 0x7F;
        }
        if (lit != 0) {
            MEM_fill(out++, -lit, 1);
            while (lit-- != 0) {
                *out++ = *in++;
            }
        }
        if (run != 0) {
            run--;
            MEM_fill(out++, run, 1);
            *out++ = *in++;
            in += run;
        }
    }
    MEM_fill(out++, 0, 1);
    return out - start;
}
#endif
