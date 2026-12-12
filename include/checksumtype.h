#ifndef CHECKSUMTYPE_H
#define CHECKSUMTYPE_H

// A checksum type's function table (ChecksumCRC32QueryType returns one).
typedef struct ChecksumTypeT {
    int (*init)();
    int (*shutdown)();
    int (*isInitialized)();
    int (*start)(void);                              // 0x0C
    int (*calculate)(const void* data, unsigned int size); // 0x10
    int (*stop)(void* result);                       // 0x14
    int (*getSize)();
} ChecksumTypeT;

#endif
