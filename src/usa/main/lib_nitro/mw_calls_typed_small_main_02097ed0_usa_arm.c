/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FSi_OpenFileDirectCommand main_02097ed0_usa
#define FSi_CloseFileCommand main_02097ef8_usa_call
#define FSi_ReadMemCallback main_02097f58_usa_call
#define FSi_WriteMemCallback main_02097f74_usa_call
#define FSi_ReadMemoryCore main_02097f94_usa_call
#define FS_InitArchive main_0209843c_usa_call
#define FS_InitFile main_02098a98_usa_body
#define FSi_OnRomReadDone main_02098fe8_usa_call
#define FSi_WriteDummyCallback main_02099054_usa_call
#define FSi_ReadDummyCallback main_020990c8_usa_call
#define FSi_EmptyArchiveProc main_020990d0_usa
#define FS_UnloadOverlayImage main_020997bc_usa_call
#define DGT_Hash1Reset main_0209986c_usa_body
#define DGT_Hash2Reset main_02099de0_usa_body
#define MI_CpuCopy8 target_020956d8
#define MI_CpuFill8 target_0209561c
#define FS_NotifyArchiveAsyncEnd target_020989ec
#define FS_EndOverlay target_020996cc
#define CARD_IsPulledOut target_0209dc94
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void MI_CpuFill8(void *destination, int value, u32 size);
extern void MI_CpuCopy8(const void *source, void *destination, u32 size);
extern void FS_NotifyArchiveAsyncEnd(struct FSArchive *archive, int result);
extern BOOL FS_EndOverlay(void *overlay);
extern BOOL CARD_IsPulledOut(void);

/* ---- fs ---- */

typedef struct FSArchive {
    u8 unused00[0x0C];
    OSThreadQueue syncQueue;       /* 0x0C */
    OSThreadQueue statusQueue;     /* 0x14 */
    u8 unused1c[0x0C];
    u8 *base;                      /* 0x28 */
    u8 unused2c[0x30];
} FSArchive;
NITRO_FIELD(FSArchive, base, 0x28);
NITRO_SIZE(FSArchive, 0x5C);

/* Opens the part [args[0], args[1]) of an archive as file args[2]. */
int FSi_OpenFileDirectCommand(FSFile *file) {
    file->top = file->args[0];
    file->position = file->args[0];
    file->bottom = file->args[1];
    file->fileId = file->args[2];
    return FS_RESULT_SUCCESS;
}

/* Nothing to do for the ROM. */
int FSi_CloseFileCommand(void) {
    return FS_RESULT_SUCCESS;
}

/* Archives in memory: read and write by copying. */

int FSi_ReadMemCallback(FSArchive *archive, void *destination, u32 offset, u32 size) {
    MI_CpuCopy8(archive->base + offset, destination, size);
    return FS_RESULT_SUCCESS;
}

int FSi_WriteMemCallback(FSArchive *archive, const void *source, u32 offset, u32 size) {
    MI_CpuCopy8(source, archive->base + offset, size);
    return FS_RESULT_SUCCESS;
}

/* Reads a file table that was loaded to memory. */
int FSi_ReadMemoryCore(FSArchive *archive, void *destination, const void *source, u32 size) {
    MI_CpuCopy8(source, destination, size);
    return FS_RESULT_SUCCESS;
}

void FS_InitArchive(FSArchive *archive) {
    MI_CpuFill8(archive, 0, sizeof(FSArchive));
    archive->syncQueue.tail = NULL;
    archive->syncQueue.head = NULL;
    archive->statusQueue.tail = NULL;
    archive->statusQueue.head = NULL;
}

void FS_InitFile(FSFile *file) {
    file->next = NULL;
    file->arg = NULL;
    file->waiting.tail = NULL;
    file->waiting.head = NULL;
    file->archive = NULL;
    file->command = FS_COMMAND_NONE;
    file->flags = 0;
}

/* The ROM archive's data has arrived, unless the card was pulled out. */
void FSi_OnRomReadDone(FSArchive *archive) {
    int result;

    if (CARD_IsPulledOut()) {
        result = FS_RESULT_ERROR;
    } else {
        result = FS_RESULT_SUCCESS;
    }
    FS_NotifyArchiveAsyncEnd(archive, result);
}

/* Nothing can be written to the ROM. */
int FSi_WriteDummyCallback(void) {
    return FS_RESULT_FAILURE;
}

/* For the ROM archive of a program that was not started from a card: there is
 * nothing to read either. */

int FSi_ReadDummyCallback(void) {
    return FS_RESULT_FAILURE;
}

int FSi_EmptyArchiveProc(void) {
    return FS_RESULT_UNSUPPORTED;
}

/* Runs the static destructors of an overlay. */
BOOL FS_UnloadOverlayImage(void *overlay) {
    FS_EndOverlay(overlay);
    return TRUE;
}

/* ---- checksums ---- */

typedef struct MD5Context {
    u32 hash[4];                   /* 0x00 */
    u32 length[2];                 /* 0x10 */
} MD5Context;

/* Starts an MD5 sum. */
void DGT_Hash1Reset(MD5Context *context) {
    context->hash[0] = 0x67452301;
    context->hash[1] = 0xEFCDAB89;
    context->hash[2] = 0x98BADCFE;
    context->hash[3] = 0x10325476;
    context->length[0] = 0;
    context->length[1] = 0;
}

typedef struct SHA1Context {
    u32 hash[5];                   /* 0x00 */
    u32 length[2];                 /* 0x14 */
    u32 used;                      /* 0x1C bytes waiting for a full block */
} SHA1Context;

/* Starts an SHA-1 sum. */
void DGT_Hash2Reset(SHA1Context *context) {
    context->hash[0] = 0x67452301;
    context->hash[1] = 0xEFCDAB89;
    context->hash[2] = 0x98BADCFE;
    context->hash[3] = 0x10325476;
    context->hash[4] = 0xC3D2E1F0;
    context->length[0] = 0;
    context->length[1] = 0;
    context->used = 0;
}
