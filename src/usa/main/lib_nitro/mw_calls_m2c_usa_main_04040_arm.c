/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FS_OpenFileDirect main_02098cc0_usa_m2c
#define FS_CloseFile main_02098dc0_usa_m2c
#define FS_ClearOverlayImage main_0209925c_usa_m2c
#define FS_ReadFileAsync main_02098f04_usa_m2c
#define FS_ReadFile main_02098f14_usa_m2c
#define FS_TryLoadTable main_02099220_usa_m2c
#define FSi_SendCommand target_02098298
#define FSi_ReadFileCore target_02098c04
#define DC_InvalidateRange target_02093df0
#define IC_InvalidateRange target_02093e64
#define MI_CpuFill8 target_0209561c
#define FS_LoadArchiveTables target_02098710
#define gFSRomArchive target_021d6614
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void DC_InvalidateRange(void *start, u32 size);
extern void IC_InvalidateRange(void *start, u32 size);
extern void MI_CpuFill8(void *destination, int value, u32 size);
extern BOOL FSi_SendCommand(FSFile *file, int command);
extern u32 FS_LoadArchiveTables(void *archive, void *buffer, u32 size);
extern int FSi_ReadFileCore(FSFile *file, void *destination, u32 size, BOOL async);
extern u8 gFSRomArchive[];

#define FS_FILE_IS_FILE 0x10
#define FS_FILE_IS_DIRECTORY 0x20

/* Opens bytes [top, bottom) of an archive as a file. */
BOOL FS_OpenFileDirect(FSFile *file, struct FSArchive *archive, u32 top, u32 bottom, u32 fileId) {
    file->archive = archive;
    file->args[2] = fileId;
    file->args[0] = top;
    file->args[1] = bottom;
    if (!FSi_SendCommand(file, FS_COMMAND_OPENFILEDIRECT)) {
        return FALSE;
    }
    file->flags = (file->flags | FS_FILE_IS_FILE) & ~FS_FILE_IS_DIRECTORY;
    return TRUE;
}

BOOL FS_CloseFile(FSFile *file) {
    if (!FSi_SendCommand(file, FS_COMMAND_CLOSEFILE)) {
        return FALSE;
    }
    file->archive = NULL;
    file->command = FS_COMMAND_NONE;
    file->flags &= ~(FS_FILE_IS_FILE | FS_FILE_IS_DIRECTORY);
    return TRUE;
}

typedef struct FSOverlayInfo {
    u32 id;                        /* 0x00 */
    u8 *address;                   /* 0x04 */
    u32 size;                      /* 0x08 code and data */
    u32 bssSize;                   /* 0x0C */
} FSOverlayInfo;

/* Before an overlay is loaded: drops the caches of its place and clears its
 * variables. */
void FS_ClearOverlayImage(FSOverlayInfo *overlay) {
    u8 *address = overlay->address;
    u32 size = overlay->size;
    u32 total = size + overlay->bssSize;

    IC_InvalidateRange(address, total);
    DC_InvalidateRange(address, total);
    MI_CpuFill8(address + size, 0, total - size);
}

/* Read on from the present position; return the number of bytes, -1 for an
 * error. The first one does not wait for the data. */

int FS_ReadFileAsync(FSFile *file, void *destination, u32 size) {
    return FSi_ReadFileCore(file, destination, size, TRUE);
}

int FS_ReadFile(FSFile *file, void *destination, u32 size) {
    return FSi_ReadFileCore(file, destination, size, FALSE);
}

/* Keeps the ROM's file tables in memory, which makes opening files faster.
 * Returns the size they need. */
u32 FS_TryLoadTable(void *buffer, u32 size) {
    return FS_LoadArchiveTables(gFSRomArchive, buffer, size);
}
