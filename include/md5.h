#ifndef MD5_H
#define MD5_H

#include "common.h"

// L. Peter Deutsch's public-domain-style MD5 implementation (the 2002 revision), linked in as C code.
// Used by tHashName64 to build 64-bit name hashes.

typedef unsigned char md5_byte_t;
typedef unsigned int md5_word_t;

typedef struct md5_state_s {
    /* 0x00 */ md5_word_t count[2];   // message length in bits, low word first
    /* 0x08 */ md5_word_t abcd[4];    // digest buffer
    /* 0x18 */ md5_byte_t buf[64];    // partial input block
} md5_state_t;

#ifdef __cplusplus
extern "C" {
#endif

void md5_init(md5_state_t* pms);
void md5_append(md5_state_t* pms, const md5_byte_t* data, int nbytes);
void md5_finish(md5_state_t* pms, md5_byte_t digest[16]);

#ifdef __cplusplus
}
#endif

#endif /* MD5_H */
