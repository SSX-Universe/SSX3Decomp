#ifndef LUNO_LUNOTABLE_H
#define LUNO_LUNOTABLE_H

#include "common.h"

namespace luno {

// A Luno script table. Only what decompiled code uses is declared.
class cLunoTableData;

class cLunoTable {
public:
    cLunoTable(int size);
    ~cLunoTable();
    void constructTable(int size);

    /* 0x0 */ cLunoTableData* Data;
};

} // namespace luno

#endif /* LUNO_LUNOTABLE_H */
