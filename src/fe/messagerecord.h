#ifndef FE_MESSAGERECORD_H
#define FE_MESSAGERECORD_H

// The career message tables, apart from messagecenter.h so the front end's static initialiser
// (_Unknown/func_002127E8, which defines gCareerMessageRecords) needn't include fe/ovstates.h: its cOVState
// constructor's " " literal would land at the start of that unit's .sdata.

#include "common.h"

// One career message category (no source name; table at 0x00441630, 61 entries). See docs/notes/data.md.
struct tUnknownMessageCategory {
    /* 0x00 */ int Type;
    /* 0x04 */ int FirstItem; // the first message record of the category
    /* 0x08 */ int Count;     // the number of message records
    /* 0x0C */ int Kind;
    /* 0x10 */ int Folder;
};

// One career message record (no source name; table at 0x004C6C08, 256 entries).
struct tUnknownMessageRecord {
    /* 0x00 */ int Item;
    /* 0x04 */ int Category;
    /* 0x08 */ int Flag;
    /* 0x0C */ int Sender;
    /* 0x10 */ unsigned int SubjectKey;
    /* 0x14 */ unsigned int BodyKey;
};

extern tUnknownMessageCategory kCareerMessageCategories[61];
extern tUnknownMessageRecord gCareerMessageRecords[256];

#endif /* FE_MESSAGERECORD_H */
