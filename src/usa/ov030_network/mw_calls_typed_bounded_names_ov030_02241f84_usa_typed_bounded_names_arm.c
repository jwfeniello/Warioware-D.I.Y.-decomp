/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ARClReadEx ov030_02241f84_usa_typed_bounded_names
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_QUElPopBack target_02242908
#define gDwcUtilArchive target_022557d0
#define FS_InitFile target_02098a98
#define FS_OpenFile target_02098d78
#define OS_Terminate target_02094ec0
#define archive_cmpBack target_022420ac
#define FS_ReadFile target_02098f14
#define FS_CloseFile target_02098dc0
#define MI_UncompressLZ8 target_02095860
#define DWCi_HEAPlFree_ target_022438d8
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Reads a file into new memory and decompresses it when its name ends in
 * ".l". `align` below 0 takes the memory from the end of the heap; the packed
 * file goes there. */
void *DWCi_ARClReadEx(const char *path, u32 *size, int align)
{
    u32 length;
    int fileAlign;
    u32 unpackedLength;
    void *unpacked;
    u32 *data;
    FileHandle file;

    DWCi_QUElPopBack(gDwcUtilArchive->openFileStack);
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) == 0)
        OS_Terminate();
    length = file.bottom - file.top;
    if (size != 0)
        *size = length;
    if (archive_cmpBack(path, (const char *)0x02251E54 /* ".l" */, 2) != 0)
        fileAlign = -4;
    else
        fileAlign = align;
    data = DWCi_HEAPlAllocEx(length, fileAlign);
    FS_ReadFile(&file, data, length);
    FS_CloseFile(&file);
    if (fileAlign > 0)
        return data;
    unpackedLength = *data >> 8;
    if (size != 0)
        *size = unpackedLength;
    unpacked = DWCi_HEAPlAllocEx(unpackedLength, align);
    MI_UncompressLZ8(data, unpacked);
    DWCi_HEAPlFree_(&data);
    return unpacked;
}
