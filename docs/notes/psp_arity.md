# PSP-named functions whose PS2 versions take fewer arguments

The manager's rule (bulletin 318): when a function has a PSP map name but the PS2 body and its callers use fewer
arguments, keep the PSP name and argument types, drop the trailing arguments the PS2 does not have, mangle the
name from what is left, and give the full PSP signature in a comment on the declaration.

| Address | PS2 symbol | PSP signature | Evidence |
|---|---|---|---|
| `0x003E3020` | `FILEDEV_init__Fii` | `FILEDEV_init(int, int, char*, int)` | Reads only a0 and a1; FILESYS_initadr passes two. |
| `0x003E3208` | `FILEDEV_open__FPCcUiPi` | `FILEDEV_open(const char*, unsigned int, int*, bool)` | Reads a0-a2; both callers (FILESYS_bypassqueuefileinfo, iFILESYS_ExecCommand) pass three. |
| `0x003E32F8` | `FILEDEV_close__Fi` | `FILEDEV_close(int, bool)` | Reads only a0; every caller passes one. |
| `0x003E34E8` | `FILEDEV_getsize__Fi` | `FILEDEV_getsize(int, char*)` | Reads only a0; every caller passes one. |
| `0x003E3350` | `FILEDEV_readreq__FiPvii` | `FILEDEV_readreq(int, void*, int, int, bool)` | Stores a1-a3; t0 is set before it is read, so there is no fifth argument; iFILESYS_ExecCommand passes four. |

FILEDEV_write (0x003E3478, `FILEDEV_write__FiPvii`) keeps the PSP's four arguments. None of these has a July 17 string. Declared in include/filesys.h.
