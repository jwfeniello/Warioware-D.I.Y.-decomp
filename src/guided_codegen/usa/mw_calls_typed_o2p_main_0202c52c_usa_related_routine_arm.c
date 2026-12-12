/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCreationToFreeBlock main_0202c52c_usa_related_routine
#define GetSaveRecordSize target_0202d410
#define StartCardLoadThread target_020074dc
#define FillEmptyGroupSlots target_020289f0
#define DC_FlushRange target_02093e28
#define GetSaveBlockOffset target_020285b4
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern int gBackupDevice;
/* Starts the device thread writing `size` bytes of `source` at `offset`. */
void StartCardLoadThread(int *device, int offset, int source, int size);
void FillEmptyGroupSlots(SaveManager *manager, int kind, int id);
void DC_FlushRange(int start, int size);
int GetSaveBlockOffset(int kind, int id);
int GetSaveRecordSize(int kind);
void ComputeRecordChecksum(CreationHeader *header);
void ComputeSaveRecordChecksum(CreationHeader *header);

/* Writes the creation in SaveManager.writeRecord to the free block found by
 * SetGroupAndFindUnused (freeId): sets the header versions, computes both
 * checksums, flushes the data cache and starts the device thread. Then puts
 * the id in the kind's current pair slot and in every placeholder slot. */
void WriteCreationToFreeBlock(SaveManager *manager, u8 kind) {
    int offset;
    CreationHeader *record;

    if (manager->freeId == -1) {
        return;
    }
    manager->writeRecord->version = CREATION_VERSION;
    manager->writeRecord->version2 = CREATION_VERSION;
    ComputeRecordChecksum(manager->writeRecord);
    ComputeSaveRecordChecksum(manager->writeRecord);
    record = manager->writeRecord;
    DC_FlushRange((int)record, GetSaveRecordSize(kind));
    offset = GetSaveBlockOffset(kind, (u8)manager->freeId);
    StartCardLoadThread(&gBackupDevice, offset, (int)record, GetSaveRecordSize(kind));
    manager->record.groupPairSlots[kind][manager->pairSlot[kind]] = (short)(manager->freeId + 1);
    FillEmptyGroupSlots(manager, kind, manager->freeId);
}
