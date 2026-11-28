#ifndef CTYPE_H
#define CTYPE_H

// Minimal stand-in for the EE C library's <ctype.h> (newlib), until the SDK headers are added.

#ifdef __cplusplus
extern "C" {
#endif

extern const char _ctype_[];

#ifdef __cplusplus
}
#endif

#define _U 01
#define _L 02
#define _S 010

#define isspace(c) ((_ctype_ + 1)[(int)(c)] & _S)
#define isupper(c) ((_ctype_ + 1)[(int)(c)] & _U)
#define islower(c) ((_ctype_ + 1)[(int)(c)] & _L)
#define toupper(c)                                  \
    __extension__({                                 \
        int __x = (c);                              \
        islower(__x) ? (__x - 'a' + 'A') : __x; \
    })
#define tolower(c)                                  \
    __extension__({                                 \
        int __x = (c);                              \
        isupper(__x) ? (__x - 'A' + 'a') : __x; \
    })

#endif /* CTYPE_H */
