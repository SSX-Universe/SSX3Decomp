#include "common.h"
#include "string.h"
#include "sharedfileio.h"

// The memory card's icon.sys layout.
typedef struct LLSIconSysT {
    /* 0x000 */ unsigned char head[4];
    /* 0x004 */ unsigned short type;
    /* 0x006 */ unsigned short nlOffset;
    /* 0x008 */ unsigned int unknown2;
    /* 0x00C */ unsigned int trans;
    /* 0x010 */ int bgCol[4][4];
    /* 0x050 */ float lightDir[3][4];
    /* 0x080 */ float lightCol[3][4];
    /* 0x0B0 */ float lightAmbient[4];
    /* 0x0C0 */ unsigned short title[34];
    /* 0x104 */ unsigned char view[64];
    /* 0x144 */ unsigned char copy[64];
    /* 0x184 */ unsigned char del[64];
    /* 0x1C4 */ unsigned char unknown3[512];
} LLSIconSysT;

// What TagFileSetSystemData takes.
typedef struct LLSSystemDataT {
    /* 0x000 */ const void* icon;
    /* 0x004 */ int iconSize;
    /* 0x008 */ LLSIconSysT iconSys;
    /* 0x3CC */ int unk3CC;
} LLSSystemDataT;

void SFIOStringToShiftJIS(const char* string, unsigned short* sjis);
int TagFileSetSystemData(const void* data);
int SLoginConvertTagFileError(int error);

INCLUDE_ASM("sharedlogin/llsharedlogin", LLSLoginSystemDataSetup);
#ifdef SKIP_ASM
// Writes the save data's icon and icon.sys.
int LLSLoginSystemDataSetup(const void* icon)
{
    int result = 0;
    LLSSystemDataT data;
    int bgColor[4][4] = { { 0, 0, 0x80, 0 }, { 0, 0, 0x80, 0 } };
    float lightDir[3][4] = { { 0.5f, 0.5f, 0.5f }, { 0.0f, -0.4f, -0.1f }, { -0.5f, -0.5f, 0.5f } };
    float lightColor[3][4] = { { 0.5f, 0.5f, 0.5f }, { 0.5f, 0.5f, 0.5f }, { 0.5f, 0.5f, 0.5f } };
    float ambient[4] = { 0.5f, 0.5f, 0.5f };

    if (icon == 0) {
        result = 7;
    }
    if (result != 0) {
        return result;
    }
    memset(&data.iconSys, 0, sizeof(data.iconSys));
    strcpy((char*)data.iconSys.head, "PS2D");
    SFIOStringToShiftJIS("EA Login", data.iconSys.title);
    data.iconSys.nlOffset = 0x10;
    data.iconSys.trans = 0x60;
    memcpy(data.iconSys.bgCol, bgColor, sizeof(bgColor));
    memcpy(data.iconSys.lightDir, lightDir, sizeof(lightDir));
    memcpy(data.iconSys.lightCol, lightColor, sizeof(lightColor));
    memcpy(data.iconSys.lightAmbient, ambient, sizeof(ambient));
    strcpy((char*)data.iconSys.view, "view.ico");
    strcpy((char*)data.iconSys.copy, "view.ico");
    strcpy((char*)data.iconSys.del, "view.ico");
    data.icon = icon;
    data.iconSize = 0x296E;
    data.unk3CC = 0x22;
    return SLoginConvertTagFileError(TagFileSetSystemData(&data));
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
SFIOStateT* _SFIOState = 0;
SFIOCallbacksT* _SFIOCallbacks = 0;
#endif
