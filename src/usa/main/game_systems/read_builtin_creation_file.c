#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern int gBackupDevice;
int RetryCardOperation(int *device);
int FS_OpenFile(u8 *file, const char *path);
int FS_CloseFile(u8 *file);
int FS_SeekFile(u8 *file, int offset, int whence);
void FS_ReadFileAsync(u8 *file, void *dest, int size);
void FS_ReadFile(u8 *file, void *dest, int size);

/* Reads the ROM file `path` (a built-in creation) into `buffer` through the
 * save manager's file handle. With `withHeader` clear the first 0x100 bytes
 * (the CreationHeader) are skipped and left alone in `buffer`. With `async`
 * set the read is only started and loadState becomes SAVE_LOAD_FILE
 * (UpdatePreviewWorker finishes it); otherwise the file is read and closed.
 * `kind` is not used. */
void ReadBuiltinCreationFile(SaveManager *manager, u8 *buffer, int kind, const char *path,
                           u8 withHeader, int size, u8 async) {
    if (FS_OpenFile(manager->file, path) == 0) {
        return;
    }
    if (withHeader == 0) {
        RetryCardOperation(&gBackupDevice);
        FS_SeekFile(manager->file, SAVE_HEADER_SIZE, 0);
    }
    if (async != 0) {
        RetryCardOperation(&gBackupDevice);
        if (withHeader != 0) {
            FS_ReadFileAsync(manager->file, buffer, size);
        } else {
            FS_ReadFileAsync(manager->file, buffer + SAVE_HEADER_SIZE, size - SAVE_HEADER_SIZE);
        }
        manager->loadState = SAVE_LOAD_FILE;
        return;
    }
    RetryCardOperation(&gBackupDevice);
    if (withHeader != 0) {
        FS_ReadFile(manager->file, buffer, size);
    } else {
        FS_ReadFile(manager->file, buffer + SAVE_HEADER_SIZE, size - SAVE_HEADER_SIZE);
    }
    FS_CloseFile(manager->file);
}
