# Sony SDK library function names

SSX 3 links Sony's EE runtime libraries (libkernl, libdma, libgraph, libcdvd, libmpeg, libipu, libdev,
libmrpc and others). Their function names were recovered on 2026-11-27 by matching code, not sizes: each
object's `.text` from the runtime library archives (versions 2.5.0 to 2.5.5) was compared with SSX 3's code,
with the fields that relocations fill in masked out (jump targets, `lui` and 16-bit immediates). An object
whose whole `.text` appears exactly once in SSX 3 names every function in it.

Result: 121 objects matched once, which named 348 functions (most from libkernl). Static helpers with names
that repeat between objects (`setup`, `Copy`, `kCopy`, `GetEntryAddress`) were left unnamed, since symbol
names must be unique here.

The SDK files themselves are not part of this repository and must never be added to it. Only the names are.

**Second pass (SDK 3.0.3):** the July 2005 SDK's libraries, read straight out of its installer data without
running it, named 33 more by the same whole-object rule: libmpeg's allocator and DMA handlers, libipu's DMA
calls, libscf (system configuration, dates) and a two-instruction function then named libc's `ctime` (it is really libgcc frame.c's
`__deregister_frame`, found from SSX Tricky's copy, 2026-12-19). Its SSL/crypto objects matched only tiny
game functions by chance and were ignored: an object of a few short functions isn't evidence on its own.

Not matched yet: libmpeg and libsdr objects whose version differs from 2.5.x (Burnout 3's debug symbols
suggest about 80 more libmpeg functions), and libraries outside that SDK (network config, keyboard).
A newer SDK release might match them.
