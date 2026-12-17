#ifndef LIBPAD_H
#define LIBPAD_H

// The PS2 pad library. Only what decompiled code uses is declared.

// Pad states (scePadGetState; the SDK's names and values).
#define scePadStateDisconn 0
#define scePadStateFindCTP1 2
#define scePadStateExecCmd 5
#define scePadStateStable 6
#define scePadStateError 7
// Request states (scePadGetReqState).
#define scePadReqStateComplete 0
#define scePadReqStateFailed 1
// scePadInfoMode terms.
#define InfoModeCurID 1
#define InfoModeCurExID 2
#ifdef __cplusplus
extern "C" {
#endif

// Closes a pad port (unnamed; see docs/unnamed_symbols.md).
int func_003FF8F0(int port, int slot);
// More libpad functions, unnamed (see docs/unnamed_symbols.md); the comments give what cPS2PadDevice::sampleButtons
// uses them for.
int func_003FF708(int port, int slot, void* dmaBuffer);                  // opens the port
int func_003FFBC0(int port, int slot);                                   // the pad state (6 stable, 2 found)
int func_003FFFA0(int port, int slot, int term, int offset);             // mode info (1 current ID, 2 extended ID)
int func_004000D8(int port, int slot, int offset, int lock);             // sets the main mode
int func_00400490(int port, int slot);                                   // whether pressure mode is available
int func_004004F0(int port, int slot);                                   // enters pressure mode
int func_003FFCD8(int port, int slot);                                   // the request state (0 done, 1 failed)
int func_003FFD60(int port, int slot, int actuator, int term);           // actuator info
int func_00400250(int port, int slot, const unsigned char* align);       // sets the actuator alignment
int func_003FFA58(int port, int slot, unsigned char* data);              // reads the pad data
int func_00400190(int port, int slot, const unsigned char* data);        // sets the motors

#ifdef __cplusplus
}
#endif

#endif /* LIBPAD_H */
