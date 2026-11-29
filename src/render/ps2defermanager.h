#ifndef RENDER_PS2DEFERMANAGER_H
#define RENDER_PS2DEFERMANAGER_H

class cDrawStateList;

class cTexKey {
public:
    /* 0x0 */ unsigned int Value;

    bool operator==(cTexKey other) const { return Value == other.Value; }
};

// No source name; one entry of cPS2DeferManager's hash chains.
struct tUnknownDeferEntry {
    /* 0x00 */ const cDrawStateList* DrawStateList;
    /* 0x04 */ cTexKey TexKey;
    /* 0x08 */ int Unknown08;               // compared with Find's int argument
    char Unknown0C[0x14 - 0x0C];
    /* 0x14 */ int Unknown14;               // entries with a non-zero value are never found
    char Unknown18[0x1C - 0x18];
    /* 0x1C */ tUnknownDeferEntry* Next;

    bool hasKey(const cDrawStateList* drawStateList, cTexKey texKey, int unknown) const
    {
        return TexKey == texKey && Unknown08 == unknown && DrawStateList == drawStateList;
    }
    bool isMatch(const cDrawStateList* drawStateList, cTexKey texKey, int unknown) const
    {
        return Unknown14 == 0 && hasKey(drawStateList, texKey, unknown);
    }
};

class cPS2DeferManager {
public:
    char Unknown00000[0x678A0];
    /* 0x678A0 */ tUnknownDeferEntry* Buckets[256];

    tUnknownDeferEntry* Find(const cDrawStateList* drawStateList, cTexKey texKey, unsigned char hash,
                             int unknown);
};

#endif
