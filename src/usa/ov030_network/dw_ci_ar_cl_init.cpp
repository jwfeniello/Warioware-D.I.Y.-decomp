#include "wwdiy/dwc_move.h"

/* Opens rom:/dwc/utility.bin as the archive "dwc:" and makes it the current
 * folder. The file starts with where its name table and its allocation table
 * are. */
extern "C" void DWCi_ARClInit()
{
    struct Range {
        u32 offset, length;
    };
    FileHandle file;
    char path[0x80];
    Range names, allocation;
    gDwcUtilArchive = (UtilArchive *)DWCi_HEAPlAllocEx(sizeof(UtilArchive), 4);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, str_rom_dwc_utility_bin))
        OS_Terminate();
    gDwcUtilArchive->lockId = OS_GetLockID();
    u32 base = file.top;
    FS_ReadFile(&file, &names, 8);
    FS_ReadFile(&file, &allocation, 8);
    FS_CloseFile(&file);
    FS_InitArchive(&gDwcUtilArchive->archive);
    if (!FS_RegisterArchiveName(&gDwcUtilArchive->archive, gDwcUtilArchiveName, 3))
        OS_Terminate();
    FS_SetArchiveProc(&gDwcUtilArchive->archive, archive_userProc, 0x602);
    if (!FS_LoadArchive(&gDwcUtilArchive->archive, base, allocation.offset, allocation.length, names.offset,
                        names.length, archive_cbRead, DWCUtilRomResource_WriteArchive))
        OS_Terminate();
    int size = FS_LoadArchiveTables(&gDwcUtilArchive->archive, 0, 0);
    gDwcUtilArchive->tables = DWCi_HEAPlAllocEx(size, 4);
    FS_LoadArchiveTables(&gDwcUtilArchive->archive, gDwcUtilArchive->tables, size);
    gDwcUtilArchive->openFileStack = DWCi_QUElFormEx(32, gDwcUtilArchive->openFiles, 4);
    OS_SPrintf(path, (const char *)0x02251E44 /* "%s:/" */, gDwcUtilArchiveName);
    FS_ChangeDir(path);
}
