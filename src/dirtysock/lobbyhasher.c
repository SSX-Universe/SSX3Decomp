#include "common.h"
#include "string.h"

// DirtySock's string and number hash tables (lobbyhasher; names from Burnout 3's DirtySock symbols, fields
// named from use).

typedef struct HashElemT {
    struct HashElemT* pNext; // 0x0
    void* pData;             // 0x4
    union {
        const char* pKey; // 0x8
        int iKey;
    };
} HashElemT;

typedef int HashCompareT(const char* pStr1, const char* pStr2);

typedef struct HasherRefT {
    int iCount;           // 0x00
    int iFlushIdx;        // 0x04 where HasherFlush looks next
    int iEnumIdx;         // 0x08
    HashElemT* pEnumElem; // 0x0C
    int iSize;            // 0x10 table slots
    HashElemT** ppTable;  // 0x14
    void* pBlocks;        // 0x18 the element blocks, linked through their first element
    HashElemT* pFree;     // 0x1C
    HashCompareT* pCompare; // 0x20
} HasherRefT;

void* LobbyAlloc(int size); // DirtySock's alloc
void LobbyFree(void* ptr); // DirtySock's free
// The key folding table: 1 for ignored characters, otherwise the character's sort value (unnamed).
extern const unsigned char _Hasher_aFoldTable[256]; // descriptive name

int HasherExpand(HasherRefT* pRef, int iCount);
int HashStrCmp(const char* pStr1, const char* pStr2);

INCLUDE_ASM("dirtysock/lobbyhasher", HasherCreate);
#ifdef SKIP_ASM
HasherRefT* HasherCreate(int iInitial, int iSize)
{
    HasherRefT* pRef;
    int iCount = (iInitial > 0) ? iInitial : 1;
    int iSlots = (iSize > 15) ? iSize : 16;
    pRef = LobbyAlloc(sizeof(*pRef));
    memset(pRef, 0, sizeof(*pRef));
    pRef->iSize = iSlots;
    pRef->ppTable = LobbyAlloc(iSlots * sizeof(HashElemT*));
    memset(pRef->ppTable, 0, pRef->iSize * sizeof(HashElemT*));
    pRef->pCompare = HashStrCmp;
    if (iCount > 0) {
        HasherExpand(pRef, iCount);
    }
    return pRef;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherDestroy);
#ifdef SKIP_ASM
void HasherDestroy(HasherRefT* pRef)
{
    void* pBlock;
    while (pRef->pBlocks != 0) {
        pBlock = pRef->pBlocks;
        pRef->pBlocks = *(void**)pBlock;
        LobbyFree(pBlock);
    }
    LobbyFree(pRef->ppTable);
    LobbyFree(pRef);
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherSetStrCompareFunc);
#ifdef SKIP_ASM
void HasherSetStrCompareFunc(HasherRefT* pRef, HashCompareT* pCompare)
{
    pRef->pCompare = pCompare;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherClear);
#ifdef SKIP_ASM
void HasherClear(HasherRefT* pRef)
{
    int iSlot;
    HashElemT* pElem;
    pRef->iCount = 0;
    for (iSlot = 0; iSlot < pRef->iSize; iSlot++) {
        while ((pElem = pRef->ppTable[iSlot]) != 0) {
            pRef->ppTable[iSlot] = pElem->pNext;
            pElem->pNext = pRef->pFree;
            pRef->pFree = pElem;
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherExpand);
#ifdef SKIP_ASM
int HasherExpand(HasherRefT* pRef, int iCount)
{
    int iBytes;
    int iResult;
    HashElemT* pBlock;
    HashElemT* pElem;
    HashElemT* pEnd;
    if (iCount < 1) {
        iCount = 1;
    }
    iCount++;
    iBytes = iCount * sizeof(HashElemT);
    pBlock = LobbyAlloc(iBytes);
    if (pBlock == 0) {
        return -1;
    }
    // the first element links the blocks for HasherDestroy
    pBlock->pNext = pRef->pBlocks;
    pRef->pBlocks = pBlock;
    pEnd = (HashElemT*)((char*)pBlock + iBytes);
    iResult = iCount - 1;
    for (pElem = pBlock + 1; pElem != pEnd; pElem++) {
        pElem->pNext = pRef->pFree;
        pRef->pFree = pElem;
    }
    return iResult;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherFlush);
#ifdef SKIP_ASM
void* HasherFlush(HasherRefT* pRef)
{
    HashElemT* pElem;
    if (pRef->iCount == 0) {
        return 0;
    }
    for (; pRef->ppTable[pRef->iFlushIdx] == 0; pRef->iFlushIdx = (pRef->iFlushIdx + 1) % pRef->iSize) {
    }
    pElem = pRef->ppTable[pRef->iFlushIdx];
    pRef->ppTable[pRef->iFlushIdx] = pElem->pNext;
    pElem->pNext = pRef->pFree;
    pRef->pFree = pElem;
    pRef->iCount--;
    return pElem->pData;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashStrHash);
#ifdef SKIP_ASM
// Case-insensitive, ignoring spaces and control characters.
int HashStrHash(HasherRefT* pRef, const char* pKey)
{
    int iHash = 0;
    for (; *pKey != 0; pKey++) {
        if (*pKey > ' ') {
            iHash = iHash * 131 + (*pKey & 0x5F);
        }
    }
    iHash &= 0x7FFFFFFF;
    return iHash % pRef->iSize;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashStrCmp);
#ifdef SKIP_ASM
// Compares two keys through the folding table, skipping the characters it maps to 1.
int HashStrCmp(const char* pStr1, const char* pStr2)
{
    int iChar1;
    int iChar2;
    int iDiff;
    do {
        while ((iChar1 = _Hasher_aFoldTable[*(unsigned char*)pStr1++]) == 1) {
        }
        while ((iChar2 = _Hasher_aFoldTable[*(unsigned char*)pStr2++]) == 1) {
        }
        iDiff = iChar1 - iChar2;
        if (iDiff != 0) {
            return iDiff;
        }
    } while (iChar1 != 0);
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashStrAdd);
#ifdef SKIP_ASM
int HashStrAdd(HasherRefT* pRef, const char* pKey, void* pData)
{
    int iSlot = HashStrHash(pRef, pKey);
    HashElemT* pElem;
    if (pRef->pFree == 0 && HasherExpand(pRef, (pRef->iCount * 3 + 10) / 2) <= 0) {
        return -1;
    }
    pElem = pRef->pFree;
    pRef->pFree = pElem->pNext;
    pElem->pKey = pKey;
    pElem->pData = pData;
    pElem->pNext = pRef->ppTable[iSlot];
    pRef->ppTable[iSlot] = pElem;
    pRef->iCount++;
    return 1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashStrReplace);
#ifdef SKIP_ASM
void* HashStrReplace(HasherRefT* pRef, const char* pKey, void* pData)
{
    HashElemT* pElem;
    void* pOld;
    for (pElem = pRef->ppTable[HashStrHash(pRef, pKey)]; pElem != 0; pElem = pElem->pNext) {
        if (pRef->pCompare(pElem->pKey, pKey) == 0) {
            pOld = pElem->pData;
            pElem->pData = pData;
            return pOld;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashStrFind);
#ifdef SKIP_ASM
void* HashStrFind(HasherRefT* pRef, const char* pKey)
{
    HashElemT* pElem;
    for (pElem = pRef->ppTable[HashStrHash(pRef, pKey)]; pElem != 0; pElem = pElem->pNext) {
        if (pRef->pCompare(pElem->pKey, pKey) == 0) {
            return pElem->pData;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashStrDel);
#ifdef SKIP_ASM
void* HashStrDel(HasherRefT* pRef, const char* pKey)
{
    HashElemT** ppLink = &pRef->ppTable[HashStrHash(pRef, pKey)];
    HashElemT* pElem;
    for (;;) {
        pElem = *ppLink;
        if (pElem == 0) {
            return 0;
        }
        if (pRef->pCompare(pElem->pKey, pKey) == 0) {
            break;
        }
        ppLink = &(*ppLink)->pNext;
    }
    *ppLink = pElem->pNext;
    pElem->pNext = pRef->pFree;
    pRef->pFree = pElem;
    pRef->iCount--;
    return pElem->pData;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashNumAdd);
#ifdef SKIP_ASM
int HashNumAdd(HasherRefT* pRef, int iKey, void* pData)
{
    int iSlot = ((iKey < 0) ? -iKey : iKey) % pRef->iSize;
    HashElemT* pElem;
    if (pRef->pFree == 0 && HasherExpand(pRef, (pRef->iCount * 3 + 10) / 2) <= 0) {
        return -1;
    }
    pElem = pRef->pFree;
    pRef->pFree = pElem->pNext;
    pElem->iKey = iKey;
    pElem->pData = pData;
    pElem->pNext = pRef->ppTable[iSlot];
    pRef->ppTable[iSlot] = pElem;
    pRef->iCount++;
    return 1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashNumReplace);
#ifdef SKIP_ASM
void* HashNumReplace(HasherRefT* pRef, int iKey, void* pData)
{
    HashElemT* pElem;
    void* pOld;
    for (pElem = pRef->ppTable[((iKey < 0) ? -iKey : iKey) % pRef->iSize]; pElem != 0; pElem = pElem->pNext) {
        if (pElem->iKey == iKey) {
            pOld = pElem->pData;
            pElem->pData = pData;
            return pOld;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashNumFind);
#ifdef SKIP_ASM
void* HashNumFind(HasherRefT* pRef, int iKey)
{
    HashElemT* pElem;
    for (pElem = pRef->ppTable[((iKey < 0) ? -iKey : iKey) % pRef->iSize]; pElem != 0; pElem = pElem->pNext) {
        if (pElem->iKey == iKey) {
            return pElem->pData;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HashNumDel);
#ifdef SKIP_ASM
void* HashNumDel(HasherRefT* pRef, int iKey)
{
    HashElemT** ppLink = &pRef->ppTable[((iKey < 0) ? -iKey : iKey) % pRef->iSize];
    HashElemT* pElem;
    for (;;) {
        pElem = *ppLink;
        if (pElem == 0) {
            return 0;
        }
        if (pElem->iKey == iKey) {
            break;
        }
        ppLink = &pElem->pNext;
    }
    *ppLink = pElem->pNext;
    pElem->pNext = pRef->pFree;
    pRef->pFree = pElem;
    pRef->iCount--;
    return pElem->pData;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherEnumInit);
#ifdef SKIP_ASM
void HasherEnumInit(HasherRefT* pRef)
{
    pRef->iEnumIdx = 0;
    pRef->pEnumElem = 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyhasher", HasherEnum);
#ifdef SKIP_ASM
// The next element's data, its key in *pKey, or 0 when every element has been seen.
void* HasherEnum(HasherRefT* pRef, const char** pKey)
{
    HashElemT* pElem;
    if (pRef->iCount == 0) {
        return 0;
    }
    if (pRef->pEnumElem == 0) {
        for (; (pRef->iEnumIdx < pRef->iSize) && (pRef->ppTable[pRef->iEnumIdx] == 0); ++pRef->iEnumIdx) {
        }
        if (pRef->iEnumIdx >= pRef->iSize) {
            return 0;
        }
        pRef->pEnumElem = pRef->ppTable[pRef->iEnumIdx++];
    }
    pElem = pRef->pEnumElem;
    pRef->pEnumElem = pElem->pNext;
    if (pKey != 0) {
        *pKey = pElem->pKey;
    }
    return pElem->pData;
}
#endif

#ifdef SKIP_ASM
// .rodata at this point of the file in retail.
const unsigned char _Hasher_aFoldTable[256] = {
    0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x7B, 0x7C, 0x7D, 0x7E, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
}; // descriptive name
#endif
