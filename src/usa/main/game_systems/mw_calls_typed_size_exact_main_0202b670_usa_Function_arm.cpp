/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCreation main_0202b670_usa_Function
#define ReadBuiltinCreationFile target_0202b578
#define SetRomDirectory target_0200136c
#define GetBuiltinMnPath target_0202d188
#define GetBuiltinGameBPath target_0202d284
#define MIi_CpuCopyFast target_020955c4
#define StartBackupRead target_02006ec8
#define ReadBackupData target_02006d1c
#define ClearGameSlotTables target_02028b90
#define GetBuiltinTPath target_0202d1dc
#define GetBuiltinTSPath target_0202d230
#define GetBuiltinGameDPath target_0202d2b0
#define GetSaveBlockOffset target_020285b4
#define IsCreationHeaderChecksumValid target_0202d95c
#define IsCreationHeaderValid target_0202da58
#define ClearCreationHeader target_0202d760
#define LoadCreation_data_020c0e00 target_020c0e00
/* NAMES END */
// Loads a creation into `buffer`. Where it comes from depends on `source`:
// a built-in file of the ROM, a header kept by the save manager, the work
// buffer, or the creation's block on the cartridge. A creation read from the
// cartridge that fails its checksum or header check is dropped: its slot is
// emptied and the buffer's header cleared.
#include "wwdiy/save.h"

typedef unsigned int u32;
typedef int s32;

#define gBackupDevice target_0219f920  // cartridge backup (save) device
#define gLoadResources LoadCreation_data_020c0e00 // passed to SetRomDirectory first
extern "C" {
extern u8 gLoadResources[];
extern u8 gBackupDevice[];
void SetRomDirectory(void *resources);
// File paths of built-in creations: (kind, index) -> "G/Mn/MNnn.GP" and so on.
const char *GetBuiltinMnPath(u32 kind, u32 index);  // Mn files (G/Mn/MNnn.GP ...)
const char *GetBuiltinTPath(u32 kind, u32 index);  // T files (G/T/Tnn.GP ...)
const char *GetBuiltinTSPath(u32 kind, u32 index);  // TS files (G/TS/TSnn.GP ...)
const char *GetBuiltinGameBPath(u32 kind, u32 index);         // G/B/Bnn.GP, kind 0 only
const char *GetBuiltinGameDPath(u32 kind, u32 index);         // G/D/Dnn.GP, kind 0 only
void ReadBuiltinCreationFile(SaveManager *manager, u8 *buffer, u32 kind, const char *path,
                           u32 withHeader, u32 size, u32 async);
void MIi_CpuCopyFast(const void *source, void *dest, u32 size);
u32 GetSaveBlockOffset(u32 kind, u32 id);
void StartBackupRead(void *device, u32 offset, void *dest, u32 size);
void ReadBackupData(void *device, u32 offset, void *dest, u32 size);
s32 IsCreationHeaderChecksumValid(void *buffer, u32 a);
s32 IsCreationHeaderValid(void *buffer);
void ClearGameSlotTables(SaveRecord *save, u32 kind, u32 slot, void *unused);
void ClearCreationHeader(void *buffer);
}

// Values of `source`.
enum LoadSource {
  LOAD_SLOT = 0,          // SaveRecord.groupSlots[kind][index]
  LOAD_BUILTIN = 1,       // built-in item `index`, if obtained
  LOAD_HEADER = 2,        // SaveManager.headers[index] (the header only)
  LOAD_SMALL_SLOT = 3,    // SaveRecord.smallSlots[kind][index]
  LOAD_BUILTIN_T = 4,      // T files
  LOAD_BUILTIN_TS = 5,     // TS files
  LOAD_EXTRA_SLOT = 6,    // SaveRecord.extraSlots[index], kind 0 only
  LOAD_BUILTIN_B = 7,     // G/B/Bnn.GP
  LOAD_BUILTIN_D = 8,     // G/D/Dnn.GP
  LOAD_PAIR_SLOT = 10     // SaveRecord.groupPairSlots[kind][index]
};

// CreationHeader as this routine copies it: the compiler copies a struct
// member by member, so this member list fixes the code of the copy
// (copying a CreationHeader compiles differently). Same size, 0x100 bytes.
struct HeaderCopy {
    u16 f00, f02;
    u32 f04;
    u8 f08[8];
    u32 f10, f14, f18;
    u8 f1c[0x19];
    u8 f35[0x13];
    u8 f48[0x13];
    u8 f5b[0x49];
    u8 fa4, fa5, fa6, fa7, fa8, fa9, faa;
    u16 fac, fae;
    u16 fb0[12];
    u16 fc8, fca, fcc;
    u8 fce;
    u8 fcf[4];
    u32 fd4;
    u16 fd8;
    u8 fda[6];
    u16 fe0;
    u32 fe4;
    u8 fe8, fe9;
    u16 fea, fec, fee;
    struct { u32 v[4]; } ff0;
};

#pragma always_inline on
// Notes that a card read is going on (UpdateSaveLoad waits for it).
static inline void SetBusy(SaveManager *manager) { manager->loadState = SAVE_LOAD_CARD; }

// Reads creation `id` of `kind` from its cartridge block: in a card thread
// when `direct`, else at once; the whole block or, without `withHeader`,
// all but the header. Returns from the caller when the data is valid.
#define LOAD_AND_CHECK() \
    offset = GetSaveBlockOffset(kind, id & 0xff); \
    if (direct) { \
        SetBusy(manager); \
        if (withHeader) { \
            StartBackupRead(gBackupDevice, offset, buffer, size); \
        } else { \
            StartBackupRead(gBackupDevice, offset + SAVE_HEADER_SIZE, buffer + SAVE_HEADER_SIZE, \
                                size - SAVE_HEADER_SIZE); \
        } \
    } else { \
        if (withHeader) { \
            ReadBackupData(gBackupDevice, offset, buffer, size); \
        } else { \
            ReadBackupData(gBackupDevice, offset + SAVE_HEADER_SIZE, buffer + SAVE_HEADER_SIZE, \
                                    size - SAVE_HEADER_SIZE); \
        } \
    } \
    if (IsCreationHeaderChecksumValid(buffer, 0) != 0 && IsCreationHeaderValid(buffer) != 0) { \
        return; \
    }

// `entry` is the slot entry (id + 1 and SLOT_* flags) for the slot sources;
// `withHeader`, `size` and `direct` are passed on to the readers.
extern "C" void LoadCreation(SaveManager *manager, u8 *buffer, u32 kind, u32 source,
                                        u32 index, u16 entry, u8 withHeader, u32 size, u8 direct,
                                        SaveRecord *save) {
    u32 offset;
    const char *path;
    s32 id;

    SetRomDirectory(gLoadResources);
    manager->loadKind = kind;
    manager->loadSource = source;
    manager->loadIndex = index;
    if (manager->loadState != SAVE_LOAD_IDLE) {
        return;
    }
    switch (source) {
    case LOAD_BUILTIN:
        if (save->itemStatus[kind][index] == ITEM_NONE) {
            return;
        }
        path = GetBuiltinMnPath(kind, index);
        ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
        return;
    case LOAD_BUILTIN_T:
        path = GetBuiltinTPath(kind, index);
        ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
        return;
    case LOAD_BUILTIN_TS:
        path = GetBuiltinTSPath(kind, index);
        ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
        return;
    case LOAD_BUILTIN_B:
        path = GetBuiltinGameBPath(kind, index);
        ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
        return;
    case LOAD_BUILTIN_D:
        path = GetBuiltinGameDPath(kind, index);
        ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
        return;
    case LOAD_SLOT:
    case LOAD_SMALL_SLOT:
    case LOAD_PAIR_SLOT:
        id = (entry & 0xff) - 1;
        switch (entry & SLOT_FLAGS) {
        case SLOT_PLACEHOLDER:
            // Not written yet: the data is still in the second work buffer.
            if (withHeader) {
                MIi_CpuCopyFast(manager->workBuffers[1], buffer, size);
            } else {
                // Indexed as rows of SAVE_HEADER_SIZE bytes; adding the size
                // to the pointer compiles differently.
                MIi_CpuCopyFast(((u8 (*)[SAVE_HEADER_SIZE])manager->workBuffers[1])[1],
                          buffer + SAVE_HEADER_SIZE, size - SAVE_HEADER_SIZE);
            }
            return;
        case SLOT_BUILTIN:
            if (id == -1) {
                return;
            }
            path = GetBuiltinMnPath(kind, id);
            ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
            return;
        case SLOT_BUILTIN_B:
            if (id == -1) {
                return;
            }
            path = GetBuiltinGameBPath(kind, id);
            ReadBuiltinCreationFile(manager, buffer, kind, path, withHeader, size, direct);
            return;
        }
        if (id == -1) {
            return;
        }
        LOAD_AND_CHECK()
        // Invalid data: empty the slot.
        switch (source) {
        case LOAD_PAIR_SLOT:
            save->groupPairSlots[kind][index] = 0;
            break;
        case LOAD_SLOT: {
            // The fourth argument of ClearGameSlotTables is not used; retail
            // passes this address, 0x600 bytes into the save plus the slot.
            u16 *slot = (u16 *)((u8 *)save + kind * 0xb6) + index + 0x300;
            slot[(OFFSET_OF(SaveRecord, groupSlots) - 0x600) / 2] = 0;  // groupSlots[kind][index]
            ClearGameSlotTables(save, kind, index, slot);
            break;
        }
        case LOAD_SMALL_SLOT:
            save->smallSlots[kind][index] = 0;
            break;
        }
        ClearCreationHeader(buffer);
        return;
    case LOAD_EXTRA_SLOT:
        id = (entry & 0xff) - 1;
        if (id == -1) {
            return;
        }
        LOAD_AND_CHECK()
        if (kind != SAVE_KIND_GAME) {
            return;
        }
        save->extraSlots[index] = 0;
        return;
    case LOAD_HEADER:
        {
            HeaderCopy *src = (HeaderCopy *)manager->headers + index;
            *(HeaderCopy *)buffer = *src;
        }
        return;
    }
}
