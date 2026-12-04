#include "common.h"
#include "dirtysock/displist.h"

INCLUDE_ASM("dirtysock/displist", DispListExpand);

INCLUDE_ASM("dirtysock/displist", DispListCompare);
#ifdef SKIP_ASM
// The sort callback for the list's entry pointers: calls the sort function on the two records.
int DispListCompare(DispListT* list, DispListEntryT** a, DispListEntryT** b)
{
    return list->sortfunc(list->sortref, list->sortarg, (*a)->record, (*b)->record);
}
#endif

INCLUDE_ASM("dirtysock/displist", DispListCreate);

INCLUDE_ASM("dirtysock/displist", DispListDestroy);

INCLUDE_ASM("dirtysock/displist", DispListClear);

INCLUDE_ASM("dirtysock/displist", DispListAdd);

INCLUDE_ASM("dirtysock/displist", DispListSet);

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

INCLUDE_ASM("dirtysock/displist", func_003EE480);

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
void DispListFilt(DispListT* list, void* ref, void* arg, DispListFuncT* func)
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
