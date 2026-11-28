#ifndef BX_BIGFILE_H
#define BX_BIGFILE_H

#include "common.h"

// A mounted .big archive. Size 0x8.
class cBigFile {
public:
    cBigFile();
    cBigFile(const char* name, int memFlags);
    ~cBigFile();
    bool close();
    bool open(const char* name, int memFlags);

    /* 0x0 */ int Handle;
    /* 0x4 */ bool Mounted;
};

#endif /* BX_BIGFILE_H */
