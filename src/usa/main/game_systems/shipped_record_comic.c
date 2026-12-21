#include "wwdiy/save.h"

void ReadBackupChipId();
void MakeBrandCode();
void MIi_CpuClearFast();
void MI_CpuCopy8();
extern u8 gCreationMagic[];
extern int gBackupDevice;
extern SaveManager gSaveManager;
extern u8 gSaveOwnerMac[6];              /* gSaveManager.record.ownerMac */
int GetSongLengthSeconds();
int IsCreationHeaderValid();

#define COMIC_SIZE 0x3800                  /* GetCreationSize(SAVE_KIND_COMIC) */

/* Fills in the header of a record that is shipped: who made it, its package
 * number and the day. `seed` also goes into the header of a game, where the
 * preview picture uses it. */
void StampShippedRecord(CreationHeader *record, int number, int seed, u16 day) {
    MI_CpuCopy8(gSaveOwnerMac, record->authorMac, 6);
    record->authorCreatedDay = gSaveManager.record.createdDay;
    record->authorSaveId = gSaveManager.record.saveId;
    ReadBackupChipId(&gBackupDevice, record->deviceId);
    record->previewSeed = seed;
    MakeBrandCode(record);
    record->addedDay = day;
    record->shippedDay = day;
    record->number = number;
    record->length = GetSongLengthSeconds(record + 1);
}

/* Makes an empty comic in the buffer, made by the save with the given MAC
 * address, creation day and id. Returns 0 and changes nothing when the buffer
 * already holds a creation. */
int InitComicArchive(CreationHeader *comic, int *authorMac, short authorCreatedDay, int authorSaveId) {
    if (IsCreationHeaderValid() != 0) {     /* (comic), still in its register */
        return 0;
    }
    MIi_CpuClearFast(0, comic, COMIC_SIZE);
    MI_CpuCopy8(gCreationMagic, comic->magic, 8);
    comic->version = CREATION_VERSION;
    comic->version2 = CREATION_VERSION;
    comic->kind = SAVE_KIND_COMIC;
    MI_CpuCopy8(authorMac, comic->authorMac, 6);
    comic->authorCreatedDay = authorCreatedDay;
    comic->authorSaveId = authorSaveId;
    return 1;
}

/* StampShippedRecord for a comic, which has no length. */
void StampShippedComic(CreationHeader *comic, int number, int seed, u16 day) {
    MI_CpuCopy8(gSaveOwnerMac, comic->authorMac, 6);
    comic->authorCreatedDay = gSaveManager.record.createdDay;
    comic->authorSaveId = gSaveManager.record.saveId;
    ReadBackupChipId(&gBackupDevice, comic->deviceId);
    comic->previewSeed = seed;
    MakeBrandCode(comic);
    comic->addedDay = day;
    comic->shippedDay = day;
    comic->number = number;
}
