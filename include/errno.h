#ifndef ERRNO_H
#define ERRNO_H

// Minimal stand-in for the EE C library's <errno.h> (newlib), until the SDK headers are added.

#define ENOMEM 12

#ifdef __cplusplus
extern "C" {
#endif

// The address of the current errno value.
int* __errno(void);

#ifdef __cplusplus
}
#endif

#define errno (*__errno())

#endif /* ERRNO_H */
