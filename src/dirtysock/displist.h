#ifndef DIRTYSOCK_DISPLIST_H
#define DIRTYSOCK_DISPLIST_H

// DirtySock display lists (displist.c): sorted, filtered lists the lobby UI shows. Real unmangled C library
// functions; the module and function names come from the Burnout 3 symbols. Field names follow their accessors.

// A list entry; the record is the caller's. A free entry holds the next free entry there instead.
typedef struct DispListEntryT {
    /* 0x0 */ void* record;
} DispListEntryT;

// Compares or filters two records (for a filter, the second is unused); ref and arg come from the setter.
typedef int (DispListFuncT)(void* ref, void* arg, void* reca, void* recb);

// Says whether a record is shown (positive shows it); ref and arg come from DispListFilt.
typedef int (DispListFiltT)(void* ref, void* arg, void* rec);

typedef struct DispListT {
    /* 0x00 */ int Unknown00; // entries to add when growing (DispListCreate's count while creating, then unknown1)
    /* 0x04 */ int Unknown04; // when positive, grow by the count * 100 / this instead (averaged with Unknown00 if set)
    /* 0x08 */ int change; // nonzero when the list must be re-sorted/filtered (DispListChange)
    /* 0x0C */ int dirty;  // DispListDirty's counter
    /* 0x10 */ int Unknown10; // entries on the free list
    /* 0x14 */ int shown;  // entries that pass the filter (DispListShown)
    /* 0x18 */ int count;  // all entries (DispListCount)
    /* 0x1C */ void* filtarg;
    /* 0x20 */ void* filtref;
    /* 0x24 */ DispListFiltT* filtfunc;
    /* 0x28 */ void* sortarg;
    /* 0x2C */ void* sortref;
    /* 0x30 */ DispListFuncT* sortfunc;
    /* 0x34 */ void* data;  // the caller's pointer (DispListDataSet/DispListDataGet)
    /* 0x38 */ DispListEntryT* Unknown38; // the free entries, linked through their record
    /* 0x3C */ DispListEntryT* Unknown3C; // the allocated entry blocks, linked through their first entry
    /* 0x40 */ DispListEntryT** index; // the shown entries in display order
} DispListT;

#ifdef __cplusplus
extern "C" {
#endif

int DispListExpand(DispListT* list);
int DispListCompare(DispListT* list, DispListEntryT** a, DispListEntryT** b);
DispListT* DispListCreate(int count, int unknown1, int unknown2);
void DispListDestroy(DispListT* list);
void DispListClear(DispListT* list);
DispListEntryT* DispListAdd(DispListT* list, void* record);
void DispListSet(DispListT* list, DispListEntryT* entry, void* record);
void* DispListGet(DispListT* list, DispListEntryT* entry);
void* DispListIndex(DispListT* list, int index);
void DispListSort(DispListT* list, void* ref, void* arg, DispListFuncT* func);
void DispListFilt(DispListT* list, void* ref, void* arg, DispListFiltT* func);
int DispListChange(DispListT* list, int set);
int DispListDirty(DispListT* list, int set);
int DispListOrder(DispListT* list);
void* DispListDel(DispListT* list, DispListEntryT* entry);
int DispListCount(DispListT* list);
int DispListShown(DispListT* list);
void DispListDataSet(DispListT* list, void* data);
void* DispListDataGet(DispListT* list);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_DISPLIST_H */
