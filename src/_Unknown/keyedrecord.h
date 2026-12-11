#ifndef _UNKNOWN_KEYEDRECORD_H
#define _UNKNOWN_KEYEDRECORD_H

// A 16-byte record found by its first word, or its first two (func_0026A970, func_0026A920). The real name isn't
// known.
struct tKeyedRecord {
    /* 0x0 */ int Key0;
    /* 0x4 */ int Key1;
    /* 0x8 */ int Unknown08;
    /* 0xC */ int Unknown0C;
};

// A count, then the records (the real name isn't known).
struct tKeyedRecordList {
    /* 0x0 */ int Count;
    /* 0x4 */ tKeyedRecord* Records;
};

#endif
