/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCreationToShelf main_0202c600_usa_m2c_sweep_sp2p4_natural_o2p
#define WriteCreationToSmallSlot main_0202c6c4_usa_m2c_sweep_sp2p4_natural_o2p
#define WriteCreationToReservedSlots main_0202c7a0_usa_m2c_sweep_sp2p4_natural_o2p
#define WriteCreationToJobSlot main_0202c854_usa_m2c_sweep_sp2p4_natural_o2p
#define GetCreationSize target_0202d410
#define StartBackupWrite target_020074dc
#define FillEmptyGroupSlots target_020289f0
#define DC_FlushRange target_02093e28
#define gBackupDevice target_0219f920
#define GetSaveBlockOffset target_020285b4
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
#define SetJobSlotEntry target_0202a434
/* NAMES END */
#include "wwdiy/save.h"

void StartBackupWrite();
void FillEmptyGroupSlots();
void SetJobSlotEntry();
void DC_FlushRange();
extern int gBackupDevice;
int GetSaveBlockOffset();
int GetCreationSize();
void SetCreationHeaderChecksum();
void SetCreationBodyChecksum();

/* The four functions here and WriteCreationToPairSlot (0x0202c52c) store
 * the creation SaveManager.writeRecord points at in the free block
 * FindFreeCreationBlock has picked (SaveManager.freeId): they stamp the
 * version and the two checksums, start writing on the worker thread, and put
 * the block's number into a slot of the save record. They differ in the slot,
 * and do nothing while no block is free. */

/* Older version, not used by the build (the current one is in
 * mw_calls_typed_sweep_sp2p4_o2p_usa_m2c_stackargs_optlevels_main_01360_arm.c):
 * into a place of the shelf, groupSlots[kind][slot]. */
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
    DC_FlushRange(creation, GetCreationSize(kind));
    offset = GetSaveBlockOffset(kind, (u8)manager->freeId);
    StartBackupWrite(&gBackupDevice, offset, creation, GetCreationSize(kind));
    manager->record.groupSlots[kind][slot] = manager->freeId + 1;
}

/* Into smallSlots[kind], at the place unknown28b3c[kind] holds. Every slot of
 * the kind that waits for a block (SLOT_PLACEHOLDER) gets it as well
 * (FillEmptyGroupSlots). */
void WriteCreationToSmallSlot(SaveManager *manager, u8 kind) {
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
    DC_FlushRange(creation, GetCreationSize(kind));
    offset = GetSaveBlockOffset(kind, (u8)manager->freeId);
    StartBackupWrite(&gBackupDevice, offset, creation, GetCreationSize(kind));
    manager->record.smallSlots[kind][manager->unknown28b3c[kind]] = manager->freeId + 1;
    FillEmptyGroupSlots(manager, kind, manager->freeId);
}

/* Only into the slots that wait for a block (SLOT_PLACEHOLDER). */
void WriteCreationToReservedSlots(SaveManager *manager, u8 kind) {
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
    DC_FlushRange(creation, GetCreationSize(kind));
    offset = GetSaveBlockOffset(kind, (u8)manager->freeId);
    StartBackupWrite(&gBackupDevice, offset, creation, GetCreationSize(kind));
    FillEmptyGroupSlots(manager, kind, manager->freeId);
}

/* Into extraSlots[selection[kind]], which holds the job games (games only),
 * and into the slots that wait for a block. */
void WriteCreationToJobSlot(SaveManager *manager, u8 kind) {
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
    DC_FlushRange(creation, GetCreationSize(kind));
    offset = GetSaveBlockOffset(kind, (u8)manager->freeId);
    StartBackupWrite(&gBackupDevice, offset, creation, GetCreationSize(kind));
    SetJobSlotEntry(manager, kind, manager->selection[kind], (u16)(manager->freeId + 1));
    FillEmptyGroupSlots(manager, kind, manager->freeId);
}
