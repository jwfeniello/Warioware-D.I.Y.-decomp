/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FS_Init main_02098a70_usa_context
#define FSi_ReadRomCallback main_0209900c_usa_context
#define FSi_RomArchiveProc main_0209905c_usa_context
#define gFSRomLock target_021d65fc
#define FSi_OnRomReadDone target_02098fe8
#define gFSInitialized target_021d65f8
#define FSi_InitRom target_020990d8
#define CARD_LockRom target_0209d464
#define CARD_UnlockRom target_0209d480
#define CARDi_ReadRom target_0209da1c
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void FSi_InitRom(u32 defaultDma);
extern void CARD_LockRom(u16 lockId);
extern void CARD_UnlockRom(u16 lockId);
extern void CARDi_ReadRom(int dma, u32 source, void *destination, u32 size, void *callback, void *arg, BOOL async);
extern void FSi_OnRomReadDone(void *archive);

typedef struct FSRomLock {
    s32 lockId;                    /* 0x00 */
    int dma;                       /* 0x04 channel to read with */
} FSRomLock;

extern BOOL gFSInitialized;
extern FSRomLock gFSRomLock;

/* Starts the file system, once. */
void FS_Init(u32 defaultDma) {
    if (gFSInitialized) {
        return;
    }
    gFSInitialized = TRUE;
    FSi_InitRom(defaultDma);
}

/* Reads from the card in the background; FSi_OnRomReadDone ends the command. */
int FSi_ReadRomCallback(void *archive, void *destination, u32 source, u32 size) {
    CARDi_ReadRom(gFSRomLock.dma, source, destination, size, FSi_OnRomReadDone, archive, TRUE);
    return FS_RESULT_PROC_ASYNC;
}

/* The ROM archive's own commands: take the card before the first one of a
 * row, give it back after the last, refuse to write. */
int FSi_RomArchiveProc(FSFile *file, int command) {
    switch (command) {
    case FS_COMMAND_ACTIVATE:
        CARD_LockRom((u16)gFSRomLock.lockId);
        return FS_RESULT_SUCCESS;
    case FS_COMMAND_IDLE:
        CARD_UnlockRom((u16)gFSRomLock.lockId);
        return FS_RESULT_SUCCESS;
    case FS_COMMAND_WRITEFILE:
        return FS_RESULT_UNSUPPORTED;
    default:
        return FS_RESULT_PROC_UNKNOWN;
    }
}
