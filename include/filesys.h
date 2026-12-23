#ifndef FILESYS_H
#define FILESYS_H

// Stand-in for EA's C file-system library (FILE_*, FILESYS_*), until its real header is reconstructed.

// File information filled in by FILESYS_bypassqueuefileinfo. Only the size is known so far.
typedef struct tFileInfo {
    /* 0x00 */ int Size;
} tFileInfo;

// The file system's options (PSP name and first fields; 0x1C in the PSP build). size holds the struct's own size
// (0x24 here). Every file load allocates and frees through malloc and free (set by FILESYS_setmemcallbacks). The PSP has
// powercallback, REAL_filedevice, DemoCdRoot and UseDisc after free; the PS2 words there are all zero and
// unidentified. Size 0x24.
typedef struct FILESYSOPTS {
    /* 0x00 */ int size;
    /* 0x04 */ char* (*malloc)(const char* name, int size, int memtype);
    /* 0x08 */ int (*free)(void* address);
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
} FILESYSOPTS;

#ifdef __cplusplus
extern "C" {
#endif
// The file system's options (the PSP's gFileSysOpts, 0x503E78 in its DWARF data; realcore/file/cmn/filesysopts).
extern FILESYSOPTS gFileSysOpts;
#ifdef __cplusplus
}
#endif

// The disc file system's settings (realcore/file/ps2/cdvd), which FILESYS_getopts and FILESYS_setopts mirror into
// gFileSysOpts (the real name isn't known).
typedef struct tCdOptions { // descriptive name
    /* 0x0 */ char* Root;     // the root directory's name, or ""
    /* 0x4 */ int NameLength; // the path length kept in each file table entry
    /* 0x8 */ int MediaMode;  // sceCdMmode's media
    /* 0xC */ int Unknown0C;
} tCdOptions;

#ifdef __cplusplus
extern "C" {
#endif

extern tCdOptions cdoptions;

// Loads a whole file into a newly allocated buffer and stores its length in *size (if size isn't null).
// Returns the buffer, or 0 if the file couldn't be read.
char* FILE_loadsize(const char* name, int* size, int memFlags);

// The same for a file that may be packed.
char* FILE_loadsizez(const char* name, int* size, int memFlags);

// Loads a whole file into a newly allocated buffer. Returns the buffer, or 0 if the file couldn't be read.
char* FILE_load(const char* name, int memFlags);

// Loads a whole file, unpacking it if it is packed (name from the symbols).
void* FILE_loadz(const char* name, int memFlags);

// Loads a whole packed file into a newly allocated buffer and returns it.
char* FILE_loadpack(const char* name, int memFlags);
char* FILE_loadpackz(const char* name, int memFlags);

// Queues an open; returns the operation's handle (0 on failure). userdata goes to the operation's callback.
int FILESYS_open(const char* name, int mode, int priority, void* userdata);
// Queue a read or write of size bytes at offset; return the operation's handle. userdata goes to its callback.
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_close(int handle, int priority, void* userdata);
// Waits for an operation to finish.
int FILESYS_waitop(int op);
// Finishes an operation and returns its result (for an open, the file handle).
int FILESYS_completeop(int op);
// Cancels a queued or running operation.
void FILESYS_cancelop(int op);
// Changes the priority of a queued operation (PSP name).
void FILESYS_priorityop(int op, int priority);
// Sets the function called when an operation finishes: callback(op, result, userdata).
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));
// An operation's status once it has finished (1 when it succeeded).
int FILESYS_opstatus(int op);
// Queue a size (of an open file), an existence check, or a big-file add or removal; return the op (0 on failure).
int FILESYS_size(int handle, int priority, void* userdata);
int FILESYS_exists(const char* name, int priority, void* userdata);
int FILESYS_addbig(const char* name, int arg1, int arg2, void* userdata);
int FILESYS_delbig(int handle, int priority, void* userdata);

struct HANDLE_def; // an open file (PSP name; 0x110 bytes on the PS2, 0x118 in the PSP build)

// What an operation does (PSP names and values).
enum FILEOPTYPE {
    FOPTYPE_unused = 0,
    FOPTYPE_used = 1,
    FOPTYPE_open = 2,
    FOPTYPE_close = 3,
    FOPTYPE_read = 4,
    FOPTYPE_write = 5,
    FOPTYPE_size = 6,
    FOPTYPE_null = 7,
    FOPTYPE_exist = 8,
    FOPTYPE_addbig = 9,
    FOPTYPE_delbig = 10,
};

// An operation's handle: its slot in the operation table in the top byte, its type, and a use count (PSP names and
// layout).
union OP_def {
    struct {
        unsigned int count : 20;
        unsigned int type : 4; // FILEOPTYPE
        unsigned int index : 8;
    } sep;
    int id;
};

// A queued file system operation (PSP name and layout). Size 0x30.
struct FILEOPERATION_def {
    /* 0x00 */ union OP_def op;
    /* 0x04 */ int cancelled;
    /* 0x08 */ volatile int status;
    /* 0x0C */ int error; // FILEERR in the PSP build
    /* 0x10 */ int priority;
    /* 0x14 */ void* userdata;
    /* 0x18 */ int value;
    /* 0x1C */ int amount;
    /* 0x20 */ void* data;
    /* 0x24 */ struct HANDLE_def* handle;
    /* 0x28 */ void (*callback)(int, int, void*);
    /* 0x2C */ struct FILEOPERATION_def* next;
};

// The memory the file system needs for this many handles, file names and operations (0 means the default:
// 16, 1000 and 32).
int FILESYS_overhead(int handles, int names, int ops);
// Sets up the file system in buffer (FILESYS_overhead bytes); returns 1, or 0 if it was already set up.
int FILESYS_initadr(int handles, int names, int ops, void* buffer);

// Runs a queued operation (PSP name and signature).
void iFILESYS_ExecCommand(struct FILEOPERATION_def* command);
// The callback FILESYS_delbig sets on its close: finishes the close, then runs the queued operation passed as
// userdata (PSP name and signature).
void iFILE_delbigclosecallback(int op, int result, void* userdata);
// FILESYS_addbig's callbacks for its open and header reads.
void iFILE_addbigopencallback(int op, int result, void* userdata);
void iFILE_addbigreadcallback(int op, int result, void* userdata);

// A function FILESYS_atomic runs on the file system's thread: atom(priority, data).
typedef int (*FILESYS_ATOM)(int priority, void* data);
// Runs atom with the file system locked and returns its result.
int FILESYS_atomic(FILESYS_ATOM atom, int flags, int priority, void* data);

// Fills in *info for a file without going through the async queue. Returns 1 when the file was found.
int FILESYS_bypassqueuefileinfo(const char* fileName, int flags, tFileInfo* info);

// Returns whether a file exists.
int BXFILE_exists(const char* name);

// A file's size (0 if it isn't found). PSP name.
int BXFILE_size(const char* name);

// hlsfile's whole-file calls (names from FIFA 2005's hlsfile object). The two unnamed ones are the forms of
// FILE_size and FILE_loadbigheader that don't abort on failure.
int FILE_exists(const char* name);
int FILE_size(const char* name);
int FILE_sizez(const char* name);
void* FILE_loadbigheader(const char* name, int memFlags);
void* FILE_loadbigheaderz(const char* name, int memFlags);
// Their atoms (static in the original): the size of a file, and a big file's header loaded into new memory.
int filesizeatom(int priority, void* data);
int scatterloadatom(int priority, void* data); // the atom of the two list loads below
int FILE_scatterload(int count, const char** names, void** results, int memFlags);
int FILE_scatterloadz(int count, const char** names, void** results, int memFlags);
int loadbigheaderatom(int priority, void* data);

// Loads a packed file into the caller's buffer of the given size.
// Returns the number of bytes copied (0 if the file couldn't be read).
int FILE_loadpackat(const char* name, void* buffer, int size);
int FILE_loadpackatz(const char* name, void* buffer, int size);

// Opens a file and stores its handle in *handle (the game passes 1 and 100 as the middle arguments).
// Returns non-zero on success.
int FILESYS_opensync(const char* name, int mode, int priority, int* handle);

// Reads size bytes at offset in an open file and waits for them; the game passes priority 100.
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority);

// Closes an open file's handle (the game passes 100 as the second argument).
int FILESYS_closesync(int handle, int priority);

// Writes size bytes at offset in an open file and waits for it; the game passes priority 100.
int FILESYS_writesync(int handle, int offset, const void* data, int size, int priority);

// Opens a big file and stores its handle in *handle (the game passes 0 and 100 as the middle arguments).
// Returns non-zero on success.
int FILESYS_addbigsync(const char* name, int arg1, int arg2, int* handle);

// Whether a file exists (the game passes 100 as the second argument).
int FILESYS_existssync(const char* name, int arg);

// An open file's size, or 0.
int FILESYS_sizesync(int handle, int priority);

// Closes a big file's handle (the game passes 100 as the second argument). Returns 0 on success.
int FILESYS_delbigsync(int handle, int arg);

// Writes size bytes of data to the host file path (the host device is put in front when missing); FILE_savez
// gives up at the first failed write. Non-zero on success.
int FILE_save(const char* path, const char* data, int size);
int FILE_savez(const char* path, const char* data, int size);
// The unpacked size of a (possibly packed) file, from its first 0x80 bytes.
int FILE_unpacksize(const char* name);
// The unpacked size of a (possibly compressed) file.
int FILE_unpacksizez(const char* name);
// Loads a (possibly compressed) file into address; returns the number of bytes loaded.
int FILE_loadatz(const char* name, void* address, int maxsize);
// Loads a file into address (PSP name; FileParser and musicsys use it).
int FILE_loadat(const char* name, void* address, int maxsize);
// The size of a BIG archive header, or 0 when data is not one.
int BIG_sizeofheader(const void* data);

// Finds the archive member with this name (or, with a null name, this index) in a BIG header. Stores its
// offset and size and returns its name, or null.
char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size);
// BIG_locateentryz.
char* BIG_locateentry(const void* data, const char* name, int index, int* offset, int* size);
// The offset of the named member in a BIG archive, or 0.
int BIG_locateoffset(const void* data, const char* name);
// The address of the named member in a BIG archive, or null.
void* BIG_locate(const void* data, const char* name);
int BIG_locateoffsetz(const void* data, const char* name);   // BIG_locateoffset through BIG_locateentryz
void* BIG_locatez(const void* data, const char* name); // BIG_locate through BIG_locateoffsetz
// The number of members in a BIG archive header (0 when data is not one).
int BIG_count(const void* data);
// The BIG header type of data (1 for the 16-bit-count format, 2 or 3 for 32-bit counts), or 0.
int BIG_typeofheader(const void* data);
int BIG_version(const void* data);                                   // the version from BIG_debuginfo
void* BIG_pointer(const void* data, int index);                      // member index's address (BIG_locateentry)
void* BIG_pointerz(const void* data, int index);                      // member index's address (BIG_locateentryz)
void BIG_locatemany(const void* data, char* names, void** addresses);   // BIG_locate for a comma-separated list
char* BIG_name(const void* data, int index, char* buffer);        // member index's name (BIG_locateentry)
char* BIG_namez(const void* data, int index, char* buffer);        // member index's name (BIG_locateentryz)
// Starts the disc file system with a file table of up to n files in files (FILESYS_initadr); returns the number of
// files, or 0.
unsigned int CDVD_init(unsigned int n, void* files);
// Copies out disc file table entry index's (from 1) name and its two values; returns the size (unnamed).
int CDVD_getentry(int index, char* name, int* first, int* second);
// Looks a path up in the disc's file table; 1 and the entry number (from 1) in *index when found (unnamed).
int CDVD_findfile(const char* name, unsigned int mode, int* index);
// Finishes the running operation with this success flag and starts the next (PSP name and signature).
void iFILESYS_CommandCompleteCallback(int success);

// Allocates the file system's memory and sets it up (0 handles, names or ops pick the defaults).
int FILESYS_init(int handles, int names, int ops);
void FILESYS_restore(void);
// An operation's error code and userdata.
int FILESYS_operror(int op);
void* FILESYS_opuserdata(int op);
// Queues an operation that does nothing.
int FILESYS_null(int handle, int priority, void* userdata);
// Sets the priority limit of the operations that may start.
void FILESYS_setminpriority(int priority);
// Set and copy the current directory.
void FILESYS_setcurrentpath(const char* path);
void FILESYS_getcurrentpath(char* dest);
// Called first by FILESYS_restore (unnamed).
void CDVD_restore(void);
// The synchronous task systemInit removes before adding its own (unnamed, 0x3E4000).
int CDVD_checkread(void);
// Fills a FILESYSOPTS with the current options (the caller sets size first), and installs one. Both return 1
// (bool on the PSP).
int FILESYS_getopts(FILESYSOPTS* pfso);
int FILESYS_setopts(const FILESYSOPTS* pfso);
// Recovers the drive after the tray was opened (unnamed); returns 0.
int CDVD_recoverread(void);
// Reads from a disc file: what FILEDEV_readreq calls for device 1 (unnamed).
int CDVD_readstep(int fd, void* data, int offset, int size);

#ifdef __cplusplus
}
#endif

// The file devices that can be used (FILEDEV_init sets bit 1 for the host and bit 0 for the disc) and the one in
// use (1 for the disc, 2 for the host). Unnamed globals (the PSP keeps the same pair).
extern int availablefilesystems;
extern int currentfilesystem;
// The host read FILEDEV_readreq queues for the sync task FILEDEV_readexec (the struct's name is unknown).
typedef struct FILEDEV_READREQ {
    /* 0x00 */ int Unknown00; // 1 while a read is pending
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
} FILEDEV_READREQ;
extern volatile FILEDEV_READREQ gReadRequest;
// A host file descriptor FILEDEV_close resets to -1 when it closes that file (unnamed).
// Declared without a size so it is reached by address, not $gp.
extern int hostreadfd; // descriptive name
// Where that file's read position is, so a read that continues it needs no seek (FILEDEV_readexec; unnamed).
extern int hostreadpos;
// The disc and host path prefixes FILESYS_setcurrentpath recognises, the current directory it keeps, its "/" and the
// memory FILESYS_restore frees. Declared without sizes so they are reached by address, not $gp.
extern const char* hostroot[];
extern const char* REAL_filedevice;
extern char currentdirectory[];
extern char D_00495D78[];
extern char* pFileDeviceMem[];
// The names FILESYS_init and the big file headers are allocated under.
extern char D_00495D28[];
extern char D_00495D68[];


// The file device layer. PSP names with C++ linkage, as in the PSP map. Some PS2 versions take fewer arguments
// than the PSP's (their bodies and callers use only these), so each mangled name follows the PS2 arguments and
// the comment gives the PSP signature (bulletin 318; docs/notes/psp_arity.md).
// Sets up the device file handles (FILESYS_initadr). PSP: FILEDEV_init(int, int, char*, int).
void FILEDEV_init(int handles, int names);
// Opens name, stores the device file in *fd and returns nonzero on success (FILESYS_bypassqueuefileinfo).
// PSP: FILEDEV_open(const char*, unsigned int, int*, bool).
int FILEDEV_open(const char* name, unsigned int flags, int* fd);
// The size of the open file fd. PSP: FILEDEV_getsize(int, char*).
int FILEDEV_getsize(int fd);
// Returns 0 on success. PSP: FILEDEV_close(int, bool).
int FILEDEV_close(int fd);
// Queue a read or write of size bytes at offset. PSP: FILEDEV_readreq(int, void*, int, int, bool) and
// FILEDEV_write(int, void*, int, int).
int FILEDEV_readreq(int fd, void* data, int offset, int size); // 1 if queued
int FILEDEV_write(int fshandle, void* buf, int offset, int bytes); // returns 0
// Turns a file name into a device path in out and its device (1 disc, 2 host) in *device.
void FILEDEV_resolvename(const char* name, char* path, int* fs);
// The pending device read FILEDEV_init's sync task does: sceLseek, sceRead, then iFILESYS_CommandCompleteCallback.
int FILEDEV_readexec(void); // returns 0
// Stored in a newly opened HANDLE_def at 0xC (the PSP stores DVDstartsector after bigoffset).
int FILEDEV_getstartsector(int fd);

// C++ linkage, as in the PSP map (BIG_debuginfo__FPCvPiPUi).
// The size of a BIG header's debug trailer (8), or 0 when there is none; stores its version and stamp.
int BIG_debuginfo(const void* bigfileptr, int* infovenom, unsigned int* infoflags);
// A case-blind strcmp: the difference at the first mismatch, or 0 (C++ linkage, as in the PSP map).
int BIG_stricmp(const char* d, const char* s);

#ifdef __cplusplus
#include "mutex.h"

// A big file added with FILESYS_addbig (PSP name). The PSP build has header, data, headersize, memflags, handle,
// fop and next; the PS2 has one word fewer before handle. Size 0x18.
struct FILEBIG_def {
    /* 0x00 */ void* header;
    /* 0x04 */ int headersize;
    /* 0x08 */ int memflags;
    /* 0x0C */ HANDLE_def* handle; // the big file's own open file
    /* 0x10 */ struct FILEOPERATION_def* fop; // the addbig operation
    /* 0x14 */ FILEBIG_def* next;
};

// An open file (PSP name). A file on the device keeps its device handle in info.fh; a member of a big file keeps
// the big file in info.pBig and its offset there in bigoffset. The PSP build also has data, DVDstartsector and
// checkforEOF. Size 0x110.
struct HANDLE_def {
    /* 0x000 */ union {
        int fh;
        FILEBIG_def* pBig;
    } info;
    /* 0x004 */ int length;
    /* 0x008 */ int bigoffset; // 0 for a file on the device
    /* 0x00C */ int DVDstartsector; // PSP name: FILEDEV_getstartsector's result at open
    /* 0x010 */ char name[0x100];
};

// The file system's state, gFileDevice (PSP name). The PSP build keeps the same layout at 0x00257B48.
// Used by filesys.cpp, reserveop and reservehandle.
struct FILE_FILEDEVICE {
    /* 0x00 */ int maxfileops;   // operation slots (FILESYS_initadr's ops)
    /* 0x04 */ int maxopen;   // open-file slots (FILESYS_initadr's handles)
    /* 0x08 */ int minpriority;   // set to 0xFF at init
    /* 0x0C */ int numopsqueued;
    /* 0x10 */ volatile int waitlevel; // volatile: iFILESYS_CommandCompleteCallback updates it while the caller polls
    /* 0x14 */ MUTEX mutex; // the file system lock
    /* 0x24 */ FILEOPERATION_def* exec; // the operation being run
    /* 0x28 */ FILEOPERATION_def* oplist; // maxfileops operations, then maxopen handles
    /* 0x2C */ char* handlelist;  // maxopen 0x110-byte HANDLE_defs
    /* 0x30 */ FILEOPERATION_def* opqhead; // queued operations, by priority
    /* 0x34 */ FILEBIG_def* bigfilelist;    // the added big files (D_00519AE4)
};
extern FILE_FILEDEVICE gFileDevice;

// Whether op is a live operation's handle: its slot's handle has the same count and type (PSP name).
static inline int OPVALID(int o)
{
    int valid = 0;
    if (o != 0 && (o & 0xFFFFF) == (gFileDevice.oplist[((OP_def*)&o)->sep.index].op.id & 0xFFFFF)) {
        valid = 1;
    }
    return valid;
}
#endif

#endif /* FILESYS_H */
