#ifndef FILESYS_H
#define FILESYS_H

// Stand-in for EA's C file-system library (FILE_*, FILESYS_*), until its real header is reconstructed.

#ifdef __cplusplus
extern "C" {
#endif

// Loads a whole file into a newly allocated buffer and stores its length in *size (if size isn't null).
// Returns the buffer, or 0 if the file couldn't be read.
char* FILE_loadsize(const char* name, int* size, int memFlags);

#ifdef __cplusplus
}
#endif

#endif /* FILESYS_H */
