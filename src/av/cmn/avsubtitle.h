#ifndef _UNKNOWNLIB_AVSUBTITLE_H
#define _UNKNOWNLIB_AVSUBTITLE_H

#include "common.h"
#include "movie/movieplayer.h"

namespace RCMP {

// One movie subtitle (PSP DWARF names and layout). Size 0x34.
class AV_SUBTITLE {
public:
    enum JUSTIFY_ENUM {
        JUST_RIGHT = 0,
        JUST_TOP = 1,
        JUST_CENTER = 2,
        JUST_LEFT = 3,
        JUST_BOTTOM = 4,
    };

    AV_SUBTITLE();
    ~AV_SUBTITLE() {}
    static void* operator new[](unsigned int size);
    static void operator delete[](void* ptr);
    void SetPosX(int PosX);
    void SetPosY(int PosY);
    void SetWidth(unsigned int Width);
    void SetHeight(unsigned int Height);
    void SetStrID(unsigned int StrID);
    void SetFrameNumber(unsigned int FrameNumber);
    void SetJustifyX(JUSTIFY_ENUM Justify);
    void SetJustifyY(JUSTIFY_ENUM Justify);
    void SetShapeIndex(unsigned int i);
    void SetA(unsigned int a);
    void SetR(unsigned int r);
    void SetG(unsigned int g);
    void SetB(unsigned int b);

    /* 0x00 */ int mPosX;
    /* 0x04 */ int mPosY;
    /* 0x08 */ unsigned int mWidth;
    /* 0x0C */ unsigned int mHeight;
    /* 0x10 */ unsigned int mStrID;
    /* 0x14 */ unsigned int mFrameNumber;
    /* 0x18 */ JUSTIFY_ENUM mJustifyX;
    /* 0x1C */ JUSTIFY_ENUM mJustifyY;
    /* 0x20 */ unsigned int mShapeIndex;
    /* 0x24 */ unsigned char mA;
    /* 0x25 */ unsigned char mR;
    /* 0x26 */ unsigned char mG;
    /* 0x27 */ unsigned char mB;
    /* 0x28 */ void* mTexturePtr;
    /* 0x2C */ void* mStringPtr;
    /* 0x30 */ void* mWrapStringPtr;
};

// A movie's subtitles (PSP DWARF names and layout). Size 0x8.
class AV_SUBTITLE_ARRAY {
public:
    AV_SUBTITLE_ARRAY();
    ~AV_SUBTITLE_ARRAY();
    static void operator delete(void* ptr);
    // Makes NumberOfSubtitle subtitles at one position and size, numbered by their string ids.
    void Init(unsigned int NumberOfSubtitle, int x, int y, unsigned int w, unsigned int h);
    // Reads the subtitles from a tab-separated text whose header row names the columns.
    void Init(void* Data, unsigned int DataSize);
    // The last subtitle that starts before Frame (the first when none does); 0 when there are none.
    AV_SUBTITLE* FindSubtitle(unsigned int Frame);
    AV_SUBTITLE* GetSubtitle(unsigned int Subtitle);
    unsigned int GetNumberOfSubtitle();

    /* 0x0 */ AV_SUBTITLE* mSubTitle;
    /* 0x4 */ unsigned int mNumberOfSubtitle;
};

} // namespace RCMP

// The subtitles are allocated and freed through the movie library's memory hooks.
inline void RCMP::AV_SUBTITLE::operator delete[](void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}

inline void RCMP::AV_SUBTITLE_ARRAY::operator delete(void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}

// The subtitle text parser's helpers (PSP DWARF names; file-static there).
void SkipWhiteSpace(char** RetString, unsigned int* StrLen);
int MyStrCmpi(const char* s1, const char* s2);
RCMP::AV_SUBTITLE::JUSTIFY_ENUM FindJust(char* CurFilePos, unsigned int FileSize);
bool ReadNumber(char** pCurFilePos, unsigned int* pFileSize, int* Number);
void FindFirstCommand(char** ppString, unsigned int* pStrLen, char** Commands, unsigned int* CommandsStrLen,
                      unsigned int NumberOfCommands, unsigned int* pFoundCommand);

#endif /* _UNKNOWNLIB_AVSUBTITLE_H */
