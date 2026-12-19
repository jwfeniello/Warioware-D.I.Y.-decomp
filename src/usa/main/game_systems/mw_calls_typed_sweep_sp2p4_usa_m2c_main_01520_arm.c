/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StampShippedRecord main_02031fb0_usa_m2c_sweep_sp2p4_byte
#define InitComicArchive main_020320e8_usa_m2c_sweep_sp2p4_byte
#define StampShippedComic main_02032178_usa_m2c_sweep_sp2p4_byte
#define gSaveManager target_021a2d24
#define MI_CpuCopy8 target_020956d8
#define ReadBackupChipId target_020075e0
#define MakeBrandCode target_0202dba0
#define gBackupDevice target_0219f920
#define gSaveOwnerMac target_021a2d7a
#define MIi_CpuClearFast target_02095568
#define gCreationMagic target_020b7d00
#define GetSongLengthSeconds target_02031e90
#define IsCreationHeaderValid target_0202da58
/* NAMES END */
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
