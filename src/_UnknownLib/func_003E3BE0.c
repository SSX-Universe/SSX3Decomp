#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3BE0", CDVD_readerthread);
#ifdef SKIP_ASM
// The read in progress.
typedef struct {
    int stepBytes; // bytes in this step
    int restBytes; // bytes left
    int offset;    // offset of the data in the sector buffer
    int lba;       // sector
    int sectors;   // sectors in this step
    int buffer;    // destination
    char* files;
    int* sector;   // the sector buffer
} tUnknownCdRead;

// The CD file system state (0x40 bytes of it are named).
typedef struct {
    int flags;
    int count;
    int thread;
    int semaphore;
    int retries; // read retries left
    int cached;  // the sector in the sector buffer
    int Unknown18;
    int Unknown1C;
    tUnknownCdRead read;
} tUnknownCdState;

extern tUnknownCdState gDiscState;
int WaitSema(int semaId);
int sceCdGetError(void);
void MEM_copy(int destination, int source, int size);
void CDVD_issueread(void);                 // issues the current step's read
void iFILESYS_CommandCompleteCallback(int result);

// The CD reader thread: waits on the semaphore for each finished CD command and moves the current disc read on
// (CDVD_readerThread in DevvyDont's decomp; name kept func_). Never returns.
void CDVD_readerthread(void)
{
    tUnknownCdRead* read = &gDiscState.read;

    while (1) {
        int flags;
        WaitSema(gDiscState.semaphore);
        if (sceCdGetError() != 0 || (gDiscState.flags & 8)) {
            flags = gDiscState.flags & ~8;
            gDiscState.flags = flags;
            if (flags & 2) {
                if (--gDiscState.retries > 0) {
                    CDVD_issueread();
                } else {
                    gDiscState.flags = flags | 4;
                }
            }
            continue;
        }
        if (gDiscState.flags & 1) {
            gDiscState.flags &= ~1;
            gDiscState.cached = read->lba;
            MEM_copy(read->buffer, (int)gDiscState.read.sector + read->offset, read->stepBytes);
        }
        if (read->restBytes > 0) {
            read->buffer += read->stepBytes;
            read->offset = 0;
            read->lba += read->sectors;
            if (read->restBytes < 0x800) {
                read->stepBytes = read->restBytes;
                gDiscState.flags |= 1;
                read->sectors = 1;
            } else if ((read->buffer & 0x3F) != 0) {
                read->stepBytes = 0x800;
                gDiscState.flags |= 1;
                read->sectors = 1;
            } else {
                int bytes = read->restBytes & -0x800;
                gDiscState.flags &= ~1;
                read->sectors = bytes >> 11;
                read->stepBytes = bytes;
            }
            read->restBytes -= read->stepBytes;
            CDVD_issueread();
        } else {
            gDiscState.flags &= ~2;
            iFILESYS_CommandCompleteCallback(1);
        }
    }
}
#endif
