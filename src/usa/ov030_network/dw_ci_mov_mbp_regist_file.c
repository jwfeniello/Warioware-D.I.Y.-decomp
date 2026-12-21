#include "wwdiy/dwc_move.h"

/* Reads the child program (this game itself when no file is named) and
 * registers it for Download Play. Returns 0 on failure. */
int DWCi_MOV_MBP_RegistFile(const MbGame *game)
{
    FileHandle handle;
    FileHandle *file;
    int registered;

    registered = 0;
    if (game->romFilePath == NULL) {
        file = NULL;
    } else {
        FS_InitFile(&handle);
        if (FS_OpenFile(&handle, game->romFilePath) == 0) {
            return 0;
        }
        file = &handle;
    }
    if (MB_GetSegmentLength(file) != 0) {
        gMovMbp->fileBufferUsed = gMovMbp->fileBuffer;
        if (gMovMbp->fileBufferUsed != NULL
            && MB_ReadSegment(file, gMovMbp->fileBufferUsed, MOV_MBP_FILE_SIZE) != 0
            && MB_RegisterFile(game, gMovMbp->fileBufferUsed) != 0) {
            registered = 1;
        }
    }
    if (file == &handle) {
        FS_CloseFile(&handle);
    }
    return registered;
}
