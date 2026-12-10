#ifndef LIBSCF_H
#define LIBSCF_H

// Stand-in for the Sony system configuration and CD clock calls, until the SDK headers are in the tree.

// The CD drive's clock; the fields are BCD.
struct sceCdCLOCK {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
};

#ifndef __cplusplus
typedef struct sceCdCLOCK sceCdCLOCK;
#endif

#ifdef __cplusplus
extern "C" {
#endif

int sceCdReadClock(sceCdCLOCK* clock);
void sceScfGetLocalTimefromRTC(sceCdCLOCK* clock);
void sceScfGetGMTfromRTC(sceCdCLOCK* clock);
int sceScfGetSpdif(void);
int sceScfGetLanguage(void);
int sceScfGetDateNotation(void);
int sceScfGetTimeNotation(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBSCF_H */
