#ifndef BE_BEINTNEWRACE_H
#define BE_BEINTNEWRACE_H

#include "common.h"

// The current race location: one field of a larger unnamed back-end global (the PSP build reads it at
// +0x30 of a struct), so it's declared without a size, which also keeps it out of small data like the original.
extern int D_00535C08[];

// Back-end interface for setting up a new race. Only the members decompiled so far are declared.
class cBENewRaceInterface {
public:
    int getLocationID() const;
};

#endif /* BE_BEINTNEWRACE_H */
