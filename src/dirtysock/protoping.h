#ifndef DIRTYSOCK_PROTOPING_H
#define DIRTYSOCK_PROTOPING_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ProtoPingRefT ProtoPingRefT;

ProtoPingRefT* ProtoPingCreate(void);
void ProtoPingDestroy(ProtoPingRefT* ref);
int ProtoPingRequestServer(ProtoPingRefT* ref, unsigned int address, const char* data, int length);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_PROTOPING_H */
