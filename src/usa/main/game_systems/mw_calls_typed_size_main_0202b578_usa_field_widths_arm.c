/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadBuiltinCreationFile main_0202b578_usa_field_widths
#define RetryCardOperation target_020076b4
#define FileReadAsync target_02098f04
#define FileRead target_02098f14
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define FS_SeekFile target_02098f24
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern int gBackupDevice;
int RetryCardOperation(int *device);
int FS_OpenFile(u8 *file, const char *path);
int FileResetSeekState(u8 *file);
int FS_SeekFile(u8 *file, int offset, int whence);
void FileReadAsync(u8 *file, void *dest, int size);
void FileRead(u8 *file, void *dest, int size);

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
            FileReadAsync(manager->file, buffer, size);
        } else {
            FileReadAsync(manager->file, buffer + SAVE_HEADER_SIZE, size - SAVE_HEADER_SIZE);
        }
        manager->loadState = SAVE_LOAD_FILE;
        return;
    }
    RetryCardOperation(&gBackupDevice);
    if (withHeader != 0) {
        FileRead(manager->file, buffer, size);
    } else {
        FileRead(manager->file, buffer + SAVE_HEADER_SIZE, size - SAVE_HEADER_SIZE);
    }
    FileResetSeekState(manager->file);
}
