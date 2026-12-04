#ifndef TAGFILE_H
#define TAGFILE_H

// EA TagFile (libTagFile.a): tagged, checksummed and optionally encrypted save files on top of SharedFileIO.
// Names come from Burnout 3's PS2 symbols.

#ifdef __cplusplus
extern "C" {
#endif

int TagFileShutdown(void);
int TagFileCloseStart(void* file);

#ifdef __cplusplus
}
#endif

#endif
