#ifndef SOUND_FILEPARSER_H
#define SOUND_FILEPARSER_H

#include "common.h"

// A reader for the sound .INF files (PSP name; CROWD.INF, the speech and mix files). The size is only an
// upper bound from cCrowdSys::func_002A6D78's frame.
class FileParser {
public:
    FileParser(const char* name, int unknown);
    ~FileParser();
    bool func_002A7BF8(const char* section);        // finds a section
    char* func_002A7DA0();                          // the next key
    char* func_002A7B08();                          // the next section's name, or 0
    bool func_002A7C68(const char* name);           // finds a section by name
    void func_002A7A20();                           // resets the cursor (unnamed)
    bool func_002A7F90();                           // at the end of the section
    // Each reads the current key's value after an "=" when the key is the one asked for (PSP names; the
    // float pair is PS2 only, named after the others).
    bool AssignString(const char* key, char* out);
    bool AssignFloat(const char* key, float* out);
    bool AssignInt(const char* key, int* out);
    bool ExpectToken(const char* token); // nonzero when the token isn't next (PSP name)
    char* GetString();                   // PSP name; 0 if there is none
    int GetInt();                        // PSP name
    float GetFloat();
    void rewind() { mCursor = mStart; }

    /* 0x000 */ int Unknown000;
    /* 0x004 */ char* mStart;
    /* 0x008 */ char* mCursor;
    /* 0x00C */ char mKey[0x804]; // the current key (descriptive name)
};

#endif /* SOUND_FILEPARSER_H */
