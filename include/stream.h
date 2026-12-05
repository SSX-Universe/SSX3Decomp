#ifndef STREAM_H
#define STREAM_H

// EA's stream library (C): reads files in chunks in the background.

#ifdef __cplusplus
extern "C" {
#endif

int STREAM_overhead(int, int, int);
int STREAM_create(int, int, int, void* buffer, int bufferSize);
void STREAM_destroy(int handle);
// PSP name; ends with the stream state at 0. STREAM_destroy calls it first.
void STREAM_kill(int handle);
int STREAM_queuefile(int handle, const char* fileName, int offset, int id);
void STREAM_cancelrequest(int handle, int request);
// The next chunk that has arrived, or 0; it is held until released.
unsigned char* STREAM_get(int handle);
void STREAM_release(int handle, void* chunk);
// Unnamed; nonzero when the queued file has been read to its end (see docs/unnamed_symbols.md).
int STREAM_isendofstream(int handle);
// Unnamed (not in the PSP build): sets a stream's greedystate; when it is set while the stream is reading, raises
// its file operation to the stream's high priority.
void func_003E0B98(int handle, int greedy);
// Unnamed: stores a level at the stream's +0x44 and calls func_003E0B98 when the stream's +0x4C crosses it.
void func_003E0B28(int handle, int level);
// Unnamed accessors (not in the PSP build's older/newer API): the handle's tap number, its tap's gettable
// count and its stream's state; 0 for a bad handle.
int func_003E0C58(int handle);
int func_003E14C8(int handle);
int func_003E14F8(int handle);

#ifdef __cplusplus
}
#endif

#endif /* STREAM_H */
