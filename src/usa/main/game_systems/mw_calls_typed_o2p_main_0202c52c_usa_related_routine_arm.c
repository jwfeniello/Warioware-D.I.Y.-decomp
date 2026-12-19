/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCreationToPairSlot main_0202c52c_usa_related_routine
#define GetCreationSize target_0202d410
#define StartBackupWrite target_020074dc
#define FillEmptyGroupSlots target_020289f0
#define DC_FlushRange target_02093e28
#define GetSaveBlockOffset target_020285b4
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern int gBackupDevice;
/* Starts the device thread writing `size` bytes of `source` at `offset`. */
void StartBackupWrite(int *device, int offset, int source, int size);
void FillEmptyGroupSlots(SaveManager *manager, int kind, int id);
void DC_FlushRange(int start, int size);
int GetSaveBlockOffset(int kind, int id);
int GetCreationSize(int kind);
void SetCreationHeaderChecksum(CreationHeader *header);
void SetCreationBodyChecksum(CreationHeader *header);

/* Writes the creation in SaveManager.writeRecord to the free block found by
 * FindFreeCreationBlock (freeId): sets the header versions, computes both
 * checksums, flushes the data cache and starts the device thread. Then puts
 * the id in the kind's current pair slot and in every placeholder slot. */
void WriteCreationToPairSlot(SaveManager *manager, u8 kind) {
    int offset;
    CreationHeader *record;

    if (manager->freeId == -1) {
        return;
    }
    manager->writeRecord->version = CREATION_VERSION;
    manager->writeRecord->version2 = CREATION_VERSION;
    SetCreationHeaderChecksum(manager->writeRecord);
    SetCreationBodyChecksum(manager->writeRecord);
    record = manager->writeRecord;
    DC_FlushRange((int)record, GetCreationSize(kind));
    offset = GetSaveBlockOffset(kind, (u8)manager->freeId);
    StartBackupWrite(&gBackupDevice, offset, (int)record, GetCreationSize(kind));
    manager->record.groupPairSlots[kind][manager->pairSlot[kind]] = (short)(manager->freeId + 1);
    FillEmptyGroupSlots(manager, kind, manager->freeId);
}
