// The WarioWare: D.I.Y. save record (USA).
//
// The record is 0x3000 bytes. The cartridge holds two copies, 0x3000 apart;
// LoadLatestSave keeps the valid copy with the newer `sequence`. The save
// manager object holds the loaded record at offset 0, followed by two
// 0x10000-byte work buffers (+0x3000, +0x13000) and its own state from
// SAVE_MANAGER_STATE.
//
// Many tables are indexed by a group 0-2 and hold 91 ("primary") or 90
// ("secondary") entries. Slot entries are u16s: low byte = id + 1 (0 =
// empty), bits 0xf000 = flags. Status bytes run 0 (locked) to 3 (complete).
// Names marked unknown have no evidence yet; see the notes per field.
#ifndef WWDIY_SAVE_H
#define WWDIY_SAVE_H

typedef unsigned char u8;
typedef unsigned short u16;

#ifndef OFFSET_OF
#define OFFSET_OF(type, field) ((int)&((type *)0)->field)
#endif
#ifndef WWDIY_CHECK
#define WWDIY_CHECK(name, condition) typedef char name[(condition) ? 1 : -1]
#endif

#define SAVE_VERSION 14
#define SAVE_RECORD_SIZE 0x3000
#define SAVE_COPIES 2
#define SAVE_MANAGER_STATE 0x28b04

// Bits of SaveRecord.flags.
#define SAVE_FLAG_SOUND_MODE 0x1       // sound output setting
#define SAVE_FLAG_100 0x100            // set by UpdateDailyRecords; unknown
#define SAVE_FLAG_COUNTER_REWARDS 0x400  // lifetime counters award items
#define SAVE_FLAG_STARTED 0x1000       // guess: record in use (else days reset)
#define SAVE_FLAG_10000 0x10000        // set in ov004; unknown

// Slot entries: low byte = id + 1 (0 = empty), high nibble = flags. An
// entry holds its id only while the flags are clear.
#define SLOT_FLAGS 0xf000
#define SLOT_ID(entry) (((entry) & 255) - 1)

// Three words copied as one block.
typedef struct ThreeWords {
  unsigned words[3];
} ThreeWords;

typedef struct SaveRecord {
  unsigned version;  // 0x0000: SAVE_VERSION
  unsigned unknown0004;  // 0x0004
  u8 magic[8];  // 0x0008: copied from a constant at creation
  unsigned unknown0010;  // 0x0010
  unsigned sequence;  // 0x0014: write counter; newer copy wins (8-bit wrap)
  u8 unknown0018[8];  // 0x0018: reset to -1 at creation
  u8 unknown0020;  // 0x0020
  u16 unknown0022;  // 0x0022
  u8 unknown0024;  // 0x0024
  u16 saveDay;  // 0x0026: day number of the last save
  u8 unknown0028[19];  // 0x0028
  u8 unknown003b[19];  // 0x003b
  unsigned saveId;  // 0x0050: random value chosen at creation
  u16 createdDay;  // 0x0054: day number at creation
  u8 ownerMac[6];  // 0x0056: console MAC address at creation
  u8 unknown005c[64];  // 0x005c
  u8 unknown009c[12];  // 0x009c
  u8 unknown00a8[600];  // 0x00a8
  u8 unknown0300[950];  // 0x0300
  u8 unknown06b6;  // 0x06b6
  u8 unknown06b7;  // 0x06b7
  u8 unknown06b8;  // 0x06b8
  ThreeWords lifetimeCounters;  // 0x06bc: kept across a reset; [0] and [2] unlock items
  ThreeWords unknown06c8;  // 0x06c8
  u16 groupPairSlots[3][2];  // 0x06d4: slot entries
  u16 groupSlots[3][91];  // 0x06e0: slot entries
  u16 extraSlots[30];  // 0x0902: group 0 only
  u16 smallSlots[3][3];  // 0x093e: slot entries
  u8 rewardOwned[3][95];  // 0x0950: 1 = obtained, 3 = done
  u8 entryStatusPrimary[30];  // 0x0a6d: 0 locked .. 3 complete
  u8 unknown0a8b[9];  // 0x0a8b
  u8 entryStatusSecondary[32];  // 0x0a94: 0 locked .. 3 complete
  u16 unknown0ab4[91];  // 0x0ab4
  u16 unknown0b6a[90];  // 0x0b6a
  u16 stat0C1E[91];  // 0x0c1e: per-entry u16 stat (meaning unknown)
  u16 stat0CD4[90];  // 0x0cd4: per-entry u16 stat (meaning unknown)
  u16 stat0D88[91];  // 0x0d88: per-entry u16 stat (meaning unknown)
  u16 stat0E3E[90];  // 0x0e3e: per-entry u16 stat (meaning unknown)
  u16 stat0EF2[91];  // 0x0ef2: per-entry u16 stat (meaning unknown)
  u16 stat0FA8[90];  // 0x0fa8: per-entry u16 stat (meaning unknown)
  u16 recordStatPrimary[91][12];  // 0x105c
  u16 recordStatSecondary[90][12];  // 0x18e4
  u16 stat2154[91];  // 0x2154: per-entry u16 stat (meaning unknown)
  u16 stat220A[90];  // 0x220a: per-entry u16 stat (meaning unknown)
  u16 unknown22be[91];  // 0x22be
  u16 unknown2374[90];  // 0x2374
  u16 menuStatPrimary[91][3];  // 0x2428
  u16 menuStatSecondary[90][3];  // 0x264a
  u16 obtainedDay[3][90];  // 0x2866: day stamps, pairs with rewardOwned
  u8 unknown2a82[22];  // 0x2a82
  u16 unknown2a98[66];  // 0x2a98
  u8 progressFlags[13];  // 0x2b1c: 0x2b21 and 0x2b22 start at 1
  unsigned flags;  // 0x2b2c: SAVE_FLAG_*
  u8 collectedCount;  // 0x2b30: items collected, at most 128
  u8 collectedOrder[128];  // 0x2b31: item ids in collection order
  u8 collectedOwned[128];  // 0x2bb1: 1 if the item id is owned
  u8 unlockStage[120];  // 0x2c31: per unlock; nonzero = used
  unsigned unknown2cac;  // 0x2cac
  ThreeWords unknown2cb0;  // 0x2cb0
  unsigned unknown2cbc;  // 0x2cbc
  unsigned unknown2cc0;  // 0x2cc0
  unsigned unknown2cc4;  // 0x2cc4
  unsigned unknown2cc8;  // 0x2cc8
  unsigned unknown2ccc;  // 0x2ccc
  unsigned unknown2cd0;  // 0x2cd0
  unsigned unknown2cd4;  // 0x2cd4
  u8 dayCount;  // 0x2cd8: days played, at most 99
  u16 lastDay;  // 0x2cda: day number when last loaded
  u8 unknown2cdc[150];  // 0x2cdc
  u8 selectedEntry;  // 0x2d72: menu entry selected at load
  u8 unknown2d73[5];  // 0x2d73
  u8 lastMac[6];  // 0x2d78: console MAC address at last save
  u8 itemsToday;  // 0x2d7e: items collected today (limit 10)
  u8 unknown2d7f;  // 0x2d7f
  u8 unknown2d80[637];  // 0x2d80
} SaveRecord;

WWDIY_CHECK(CheckSaveSize, sizeof(SaveRecord) == SAVE_RECORD_SIZE);
WWDIY_CHECK(CheckSaveCounters, OFFSET_OF(SaveRecord, lifetimeCounters) == 0x6bc);
WWDIY_CHECK(CheckSaveFlags, OFFSET_OF(SaveRecord, flags) == 0x2b2c);
WWDIY_CHECK(CheckSaveDayCount, OFFSET_OF(SaveRecord, dayCount) == 0x2cd8);
WWDIY_CHECK(CheckSaveLastMac, OFFSET_OF(SaveRecord, lastMac) == 0x2d78);

#endif
