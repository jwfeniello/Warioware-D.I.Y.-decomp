#include "wwdiy/save.h"

extern int gBackupDevice;
int GetSaveBlockOffset(int, u8);
int GetCreationSize(u8);
void StartBackupWrite(void *, int, int, int);
void SetCreationHeaderChecksum(void *);
void SetCreationBodyChecksum(void *);
void DC_FlushRange(int, int);

/* Stores the creation SaveManager.writeRecord points at in the free block
 * FindFreeCreationBlock has picked, and in place `slot` of the shelf
 * (groupSlots[kind]): stamps the version and the two checksums, starts
 * writing on the worker thread and puts the block's number into the slot.
 * Does nothing while no block is free. The variants for the other slots are
 * in src/usa/main/game_systems/creation_write_slots.c. */
void WriteCreationToShelf(SaveManager *manager, u8 kind, int slot) {
    int offset;
    CreationHeader *creation;

    if (manager->freeId == -1) {
        return;
    }
    manager->writeRecord->version = CREATION_VERSION;
    manager->writeRecord->version2 = CREATION_VERSION;
    SetCreationHeaderChecksum(manager->writeRecord);
    SetCreationBodyChecksum(manager->writeRecord);
    creation = manager->writeRecord;
    DC_FlushRange((int)creation, GetCreationSize(kind));
    offset = GetSaveBlockOffset((int)kind, (u8)manager->freeId);
    StartBackupWrite(&gBackupDevice, offset, (int)creation, GetCreationSize(kind));
    manager->record.groupSlots[kind][slot] = manager->freeId + 1;
}
