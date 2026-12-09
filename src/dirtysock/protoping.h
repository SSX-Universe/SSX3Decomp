#ifndef DIRTYSOCK_PROTOPING_H
#define DIRTYSOCK_PROTOPING_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ProtoPingRefT ProtoPingRefT;

// A ping reply (DirtySock). Only the member used by decompiled code is named. Size 0x10.
typedef struct ProtoPingResponseT {
    /* 0x0 */ int Unknown00; // the round trip time in milliseconds
    /* 0x4 */ int Unknown04; // the address that answered
    /* 0x8 */ int Unknown08; // the request's sequence number, as ProtoPingRequestServer returns it
    /* 0xC */ char Unknown0C[0x4];
} ProtoPingResponseT;

ProtoPingRefT* ProtoPingCreate(void);
void ProtoPingDestroy(ProtoPingRefT* ref);
int ProtoPingRequestServer(ProtoPingRefT* ref, unsigned int address, const char* data, int length);
int ProtoPingResponse(ProtoPingRefT* ref, char* data, int* length, ProtoPingResponseT* response);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_PROTOPING_H */
