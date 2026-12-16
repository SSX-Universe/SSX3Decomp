// DirtySock's lobbysort object (Burnout 3 PS2 debug symbols: LobbyMSort).
#include "common.h"
#include "string.h"

INCLUDE_ASM("dirtysock/lobbysort", LobbyMSort);
#ifdef SKIP_ASM
void* LobbyAlloc(int size); // DirtySock's alloc
void LobbyFree(void* ptr); // DirtySock's free

// 95.91%: same behaviour, see docs/problematic_functions.md. EA DirtySock (C).
// DirtySock's stable sort: a natural merge sort over pointers to the elements, then the elements are moved into
// place one permutation cycle at a time. Arrays under 512 entries and elements up to 0x400 bytes stay on the stack.
void LobbyMSort(void* ref, char* base, int count, int size, int (*compare)(void* ref, void* left, void* right))
{
    int stackRuns[0x200];
    char** order[2];
    char* stackOrder[2][0x200];
    char stackElement[0x400];
    int* runs;
    char* element;
    int pass;
    char** src;

    if (count < 2) {
        return;
    }
    if (count < 0x200) {
        order[0] = stackOrder[0];
        runs = stackRuns;
        order[1] = stackOrder[1];
    } else {
        runs = LobbyAlloc(count * 4);
        order[0] = LobbyAlloc(count * 4);
        order[1] = LobbyAlloc(count * 4);
    }
    if (size <= 0x400) {
        element = stackElement;
    } else {
        element = LobbyAlloc(size);
    }

    // Split into runs that are already in order.
    {
        char* next;
        char* end;
        int* run;

        end = base + count * size;
        next = base + size;
        src = order[0];
        *src = base;
        run = runs;
        *run = 1;
        while (next != end) {
            if (compare(ref, *src, next) <= 0) {
                (*run)++;
            } else {
                *++run = 1;
            }
            *++src = next;
            next += size;
        }
        run++;
        run[0] = 0;
        run[1] = 0;
    }

    // Merge neighbouring runs until one is left.
    for (pass = 0; runs[1] != 0; pass++) {
        char** out = order[(pass & 1) ^ 1];
        int* merged = runs;
        int* pair = runs + 2;
        char** right;
        char** rightEnd;
        char** left;
        char** leftEnd;
        int leftCount;
        int rightCount;

        src = order[pass & 1];
        leftCount = runs[0];
        rightCount = runs[1];
        right = src + leftCount;
        leftEnd = right;
        rightEnd = right + rightCount;
        left = src;

        while (leftCount != 0) {
            while (1) {
                if (left == leftEnd) {
                    if (right == rightEnd) {
                        break;
                    }
                    *out++ = *right++;
                } else if (right == rightEnd) {
                    *out++ = *left++;
                } else if (compare(ref, *left, *right) <= 0) {
                    *out++ = *left++;
                } else {
                    *out++ = *right++;
                }
            }
            *merged++ = leftCount + rightCount;
            src = rightEnd;
            leftCount = *pair++;
            rightCount = *pair++;
            right = src + leftCount;
            leftEnd = right;
            rightEnd = right + rightCount;
            left = src;
        }
        merged[0] = 0;
        merged[1] = 0;
    }

    if (pass != 0) {
        char** sorted = order[pass & 1];
        int i;

        for (i = 0; i < count; i++) {
            if (sorted[i] != 0) {
                int to;
                int from;

                memcpy(element, sorted[i], size);
                to = i;
                while ((from = (sorted[to] - base) / size) != i) {
                    memcpy(sorted[to], sorted[from], size);
                    sorted[to] = 0;
                    to = from;
                }
                memcpy(sorted[to], element, size);
                sorted[to] = 0;
            }
        }
    }

    if (runs != stackRuns) {
        LobbyFree(runs);
        LobbyFree(order[0]);
        LobbyFree(order[1]);
    }
    if (element != stackElement) {
        LobbyFree(element);
    }
}
#endif
