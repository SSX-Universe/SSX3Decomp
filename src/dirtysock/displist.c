#include "common.h"
#include "dirtysock/displist.h"
#include <string.h>

void* func_002591E8(int size);
void func_00259210(void* ptr);
void func_003EF210(void* ref, void* base, int count, int size,
                   int (*compare)(DispListT* list, DispListEntryT** a, DispListEntryT** b));

INCLUDE_ASM("dirtysock/displist", DispListExpand);
#ifdef SKIP_ASM
// Allocates a block of free entries (the count from Unknown00/Unknown04, at least 2) and grows the index to
// match; returns how many entries were added, or 0 if the allocation failed.
int DispListExpand(DispListT* list)
{
    int num;
    int size;
    DispListEntryT* block;
    DispListEntryT** index;

    if (list->Unknown04 <= 0) {
        num = list->Unknown00;
        if (num <= 0) {
            num = 1;
        }
    } else if (list->Unknown00 == 0) {
        num = list->count * 100 / list->Unknown04;
    } else {
        num = (list->Unknown00 + list->count * 100 / list->Unknown04) / 2;
    }
    if (num < 2) {
        num = 2;
    }
    num += 2;
    size = num * sizeof(DispListEntryT);
    block = func_002591E8(size);
    if (block == 0) {
        return 0;
    }
    memset(block, 0, size);
    block[0].record = list->Unknown3C;
    block[size / sizeof(DispListEntryT) - 1].record = (void*)-1;
    list->Unknown3C = block;
    for (num = 1; block[num].record == 0; num++) {
        block[num].record = list->Unknown38;
        list->Unknown38 = &block[num];
    }
    list->Unknown10 += num - 1;
    index = func_002591E8((list->count + list->Unknown10) * 8);
    if (list->index != 0) {
        memcpy(index, list->index, list->count * sizeof(DispListEntryT*));
        func_00259210(list->index);
    }
    list->index = index;
    return num - 1;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListCompare);
#ifdef SKIP_ASM
// The sort callback for the list's entry pointers: calls the sort function on the two records.
int DispListCompare(DispListT* list, DispListEntryT** a, DispListEntryT** b)
{
    return list->sortfunc(list->sortref, list->sortarg, (*a)->record, (*b)->record);
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListCreate);
#ifdef SKIP_ASM
// A new empty list with count free entries; later growth uses unknown1 and unknown2 (Unknown00/Unknown04).
DispListT* DispListCreate(int count, int unknown1, int unknown2)
{
    DispListT* list = func_002591E8(sizeof(DispListT));
    memset(list, 0, sizeof(DispListT));
    list->Unknown00 = count;
    DispListExpand(list);
    list->Unknown00 = unknown1;
    list->Unknown04 = unknown2;
    return list;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListDestroy);
#ifdef SKIP_ASM
void DispListDestroy(DispListT* list)
{
    while (list->Unknown3C != 0) {
        DispListEntryT* block = list->Unknown3C;
        list->Unknown3C = block->record;
        func_00259210(block);
    }
    func_00259210(list->index);
    func_00259210(list);
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListClear);
#ifdef SKIP_ASM
// Frees every entry (the records are the caller's) and marks the list changed.
void DispListClear(DispListT* list)
{
    int i;
    for (i = 0; i < list->count; i++) {
        DispListEntryT* entry = list->index[i];
        entry->record = list->Unknown38;
        list->Unknown38 = entry;
    }
    list->change = 1;
    list->Unknown10 += list->count;
    list->count = 0;
    list->shown = 0;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListAdd);
#ifdef SKIP_ASM
// Adds a record at the end, growing the list if no entry is free; the list changes if the record is shown.
// Returns the new entry, or null if the list could not grow.
DispListEntryT* DispListAdd(DispListT* list, void* record)
{
    DispListEntryT* entry;
    if (list->Unknown38 == 0 && DispListExpand(list) <= 0) {
        return 0;
    }
    entry = list->Unknown38;
    list->Unknown38 = entry->record;
    entry->record = record;
    list->index[list->count] = entry;
    list->count++;
    list->Unknown10--;
    if (list->filtfunc == 0 || list->filtfunc(list->filtref, list->filtarg, entry->record) > 0) {
        list->change++;
    }
    return entry;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListSet);
#ifdef SKIP_ASM
// Replaces an entry's record; the list changes if the old or the new record is shown.
void DispListSet(DispListT* list, DispListEntryT* entry, void* record)
{
    if (list->filtfunc == 0 || list->filtfunc(list->filtref, list->filtarg, entry->record) > 0
        || list->filtfunc(list->filtref, list->filtarg, record) > 0) {
        list->change++;
    }
    entry->record = record;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListGet);
#ifdef SKIP_ASM
void* DispListGet(DispListT* list, DispListEntryT* entry)
{
    if (entry == 0) {
        return 0;
    }
    return entry->record;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListDel);
#ifdef SKIP_ASM
// Removes an entry and frees it; returns its record, or null if the entry is not in the list.
void* DispListDel(DispListT* list, DispListEntryT* entry)
{
    int i;
    void* record;
    for (i = 0; i < list->count; i++) {
        if (list->index[i] == entry) {
            break;
        }
    }
    if (i == list->count) {
        return 0;
    }
    if (i < list->shown) {
        list->shown--;
        list->change++;
    }
    list->count--;
    for (; i < list->count; i++) {
        list->index[i] = list->index[i + 1];
    }
    record = entry->record;
    entry->record = list->Unknown38;
    list->Unknown38 = entry;
    list->Unknown10++;
    return record;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListCount);
#ifdef SKIP_ASM
int DispListCount(DispListT* list)
{
    return list->count;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListShown);
#ifdef SKIP_ASM
int DispListShown(DispListT* list)
{
    return list->shown;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListIndex);
#ifdef SKIP_ASM
// The record shown at position index, or null.
void* DispListIndex(DispListT* list, int index)
{
    if (list == 0 || index < 0 || index >= list->count) {
        return 0;
    }
    return list->index[index]->record;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListSort);
#ifdef SKIP_ASM
void DispListSort(DispListT* list, void* ref, void* arg, DispListFuncT* func)
{
    if (list->count > 0) {
        list->change = 1;
    }
    list->sortref = ref;
    list->sortarg = arg;
    list->sortfunc = func;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListFilt);
#ifdef SKIP_ASM
void DispListFilt(DispListT* list, void* ref, void* arg, DispListFiltT* func)
{
    if (list->count > 0) {
        list->change = 1;
    }
    list->filtref = ref;
    list->filtarg = arg;
    list->filtfunc = func;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListChange);
#ifdef SKIP_ASM
int DispListChange(DispListT* list, int set)
{
    if (set) {
        list->change++;
    }
    return list->change > 0;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListDirty);
#ifdef SKIP_ASM
int DispListDirty(DispListT* list, int set)
{
    if (set) {
        list->dirty++;
    }
    return list->dirty > 0;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListOrder);
#ifdef SKIP_ASM
// Brings the index up to date: the shown entries first (sorted if there is a sort function), then the
// filtered-out ones. Returns 0 if nothing changed, 1 if the list was only dirty, 2 if it was rebuilt.
int DispListOrder(DispListT* list)
{
    DispListEntryT** dst;
    DispListEntryT** end;
    DispListEntryT** src;

    if (list->change + list->dirty == 0) {
        return 0;
    }
    if (list->change == 0) {
        list->dirty = 0;
        return 1;
    }
    dst = list->index;
    end = dst + list->count;
    for (src = dst; src != list->index + list->count; src++) {
        if (list->filtfunc == 0 || list->filtfunc(list->filtref, list->filtarg, (*src)->record) > 0) {
            *dst++ = *src;
        } else {
            *end++ = *src;
        }
    }
    list->shown = dst - list->index;
    for (src = list->index + list->count; src != end; src++) {
        *dst++ = *src;
    }
    list->count = dst - list->index;
    if (list->sortfunc != 0) {
        func_003EF210(list, list->index, list->shown, sizeof(DispListEntryT*), DispListCompare);
    }
    list->change = 0;
    list->dirty = 0;
    return 2;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListDataSet);
#ifdef SKIP_ASM
void DispListDataSet(DispListT* list, void* data)
{
    list->data = data;
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListDataGet);
#ifdef SKIP_ASM
void* DispListDataGet(DispListT* list)
{
    return list->data;
}
#endif
