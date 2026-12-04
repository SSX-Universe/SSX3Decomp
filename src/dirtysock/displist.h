#ifndef DIRTYSOCK_DISPLIST_H
#define DIRTYSOCK_DISPLIST_H

// DirtySock display lists (displist.c): sorted, filtered lists the lobby UI shows. Real unmangled C library
// functions; the module and function names come from the Burnout 3 symbols. Field names follow their accessors.

// A list entry; the record is the caller's.
typedef struct DispListEntryT {
    /* 0x0 */ void* record;
} DispListEntryT;

// Compares or filters two records (for a filter, the second is unused); ref and arg come from the setter.
typedef int (DispListFuncT)(void* ref, void* arg, void* reca, void* recb);

typedef struct DispListT {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ int change; // nonzero when the list must be re-sorted/filtered (DispListChange)
    /* 0x0C */ int dirty;  // DispListDirty's counter
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int shown;  // entries that pass the filter (DispListShown)
    /* 0x18 */ int count;  // all entries (DispListCount)
    /* 0x1C */ void* filtarg;
    /* 0x20 */ void* filtref;
    /* 0x24 */ DispListFuncT* filtfunc;
    /* 0x28 */ void* sortarg;
    /* 0x2C */ void* sortref;
    /* 0x30 */ DispListFuncT* sortfunc;
    /* 0x34 */ void* data;  // the caller's pointer (DispListDataSet/DispListDataGet)
    /* 0x38 */ char Unknown38[0x8];
    /* 0x40 */ DispListEntryT** index; // the shown entries in display order
} DispListT;

#ifdef __cplusplus
extern "C" {
#endif

int DispListCompare(DispListT* list, DispListEntryT** a, DispListEntryT** b);
void* DispListGet(DispListT* list, DispListEntryT* entry);
void* DispListIndex(DispListT* list, int index);
void DispListSort(DispListT* list, void* ref, void* arg, DispListFuncT* func);
void DispListFilt(DispListT* list, void* ref, void* arg, DispListFuncT* func);
int DispListChange(DispListT* list, int set);
int DispListDirty(DispListT* list, int set);
int DispListCount(DispListT* list);
int DispListShown(DispListT* list);
void DispListDataSet(DispListT* list, void* data);
void* DispListDataGet(DispListT* list);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_DISPLIST_H */
