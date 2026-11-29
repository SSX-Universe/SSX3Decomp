#ifndef FE_MESSAGECENTER_H
#define FE_MESSAGECENTER_H

// The messages and which of them have been read (no source name).
struct tUnknownMessageList {
    /* 0x00 */ char Unknown00[0xC8];
    /* 0xC8 */ unsigned int ReadFlags;
    /* 0xCC */ unsigned char Count;
};

// Unnamed (see docs/unnamed_symbols.md).
tUnknownMessageList* func_001E39F8();
// The number of unread messages.
int func_001E3408();

#endif /* FE_MESSAGECENTER_H */
