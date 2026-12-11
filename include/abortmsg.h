#ifndef ABORTMSG_H
#define ABORTMSG_H

// EA RealCore abort messages (realcore/system/cmn/abortmsg, C linkage). Names from the PSP build.
extern "C" {
// Formats a message and passes it to the abort message handler.
void REAL_abortmessage(const char* format, ...);
// Prints "ERROR: " and the message (and the file and line, when one is set) to print channel 2, then calls
// REAL_exit.
void SYSTEM_abortmessage(const char* format, ...);
// The abort message handler (realcore/system/ps2/inittmr defines it; SYSTEM_abortmessage by default).
extern void (*REALabortmessage)(const char* format, ...);
}

#endif /* ABORTMSG_H */
