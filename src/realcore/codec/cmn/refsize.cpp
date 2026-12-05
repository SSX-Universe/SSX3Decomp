#include "common.h"
#include "refpack.h"

INCLUDE_ASM("realcore/codec/cmn/refsize", sizerefpack);
#ifdef SKIP_ASM
// The unpacked size of RefPack data; when size is given, also walks the commands to store the packed size there.
int sizerefpack(const void* src, int* size)
{
    const unsigned char* s;
    unsigned int len;
    unsigned int first;
    unsigned int run;
    unsigned int second;
    unsigned int third;
    unsigned int fourth;

    len = 0;
    if (src != 0) {
        s = (const unsigned char*)src;
        // A 5-byte header when the first byte's low bit is set (a 4-byte packed size follows), else 2 bytes.
        if ((s[0] << 8) & 0x100) {
            s += 5;
        } else {
            s += 2;
        }
        len = *s++;
        len = (len << 8) + *s++;
        len = (len << 8) + *s++;
        if (size != 0) {
            for (;;) {
                first = *s++;
                if (!(first & 0x80)) {
                    second = *s++;
                    run = first & 3;
                    s += run;
                } else if (!(first & 0x40)) {
                    second = *s++;
                    third = *s++;
                    run = second >> 6;
                    s += run;
                } else if (!(first & 0x20)) {
                    second = *s++;
                    third = *s++;
                    fourth = *s++;
                    run = first & 3;
                    s += run;
                } else {
                    run = ((first & 0x1F) << 2) + 4;
                    if (run <= 0x70) {
                        s += run;
                        continue;
                    }
                    // The end command: its last literal bytes.
                    run = first & 3;
                    s += run;
                    break;
                }
            }
            *size = s - (const unsigned char*)src;
        }
    }
    return len;
}
#endif
