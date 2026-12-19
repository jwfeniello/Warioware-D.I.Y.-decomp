/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ARClInit ov030_02241c8c_usa_DWCi_ARClInit
#define gDwcUtilArchive target_022557d0
#define OS_Terminate target_02094ec0
#define DWCi_HEAPlAllocEx target_022438b4
#define FS_ReadFile target_02098f14
#define gDwcUtilArchiveName target_0224efe8
#define FS_LoadArchiveTables target_02098710
#define FS_InitFile target_02098a98
#define FS_OpenFile target_02098d78
#define str_rom_dwc_utility_bin target_02251e2c
#define OS_GetLockID target_02092c0c
#define FS_CloseFile target_02098dc0
#define FS_InitArchive target_0209843c
#define FS_RegisterArchiveName target_020984a8
#define FS_SetArchiveProc target_020989cc
#define archive_userProc target_02241ec8
#define FS_LoadArchive target_020985e0
#define archive_cbRead target_02241f2c
#define DWCUtilRomResource_WriteArchive target_02241f7c
#define DWCi_QUElFormEx target_02242854
#define OS_SPrintf target_02092cbc
#define FS_ChangeDir target_02098f90
/* NAMES END */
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
