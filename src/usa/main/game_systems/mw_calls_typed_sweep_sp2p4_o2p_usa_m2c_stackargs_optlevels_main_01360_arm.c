/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCreationToShelf main_0202c600_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define GetCreationSize target_0202d410
#define gBackupDevice target_0219f920
#define GetSaveBlockOffset target_020285b4
#define StartBackupWrite target_020074dc
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
#define DC_FlushRange target_02093e28
/* NAMES END */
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
 * in mw_calls_typed_sweep_sp2p4_o2p_usa_m2c_optlevels_main_01360_arm.c. */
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
