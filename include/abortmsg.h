#ifndef ABORTMSG_H
#define ABORTMSG_H

#include "common.h"

// EA RealCore abort messages (realcore/system/cmn/abortmsg, C linkage). Names from the PSP build.
extern "C" {
// Formats a message and passes it to the abort message handler.
void REAL_abortmessage(const char* format, ...);
// Prints "ERROR: " and the message (and the file and line, when one is set) to print channel 2, then calls
// REAL_exit.
void SYSTEM_abortmessage(const char* format, ...);
// The abort message handler (realcore/system/ps2/inittmr defines it; SYSTEM_abortmessage by default).
extern void (*REALabortmessage)(const char* format, ...);
// Cleared while the scripter's AttachData asks BIG_sizeofheader about its data (realcore/system/ps2/inittmr; name
// unknown).
extern int REALabortflag LIBRARY_DATA;
}

#endif /* ABORTMSG_H */
