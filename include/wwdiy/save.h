// The WarioWare D.I.Y. save record (USA) and the save manager that holds it.
//
// The record is 0x3000 bytes. The cartridge holds two copies, 0x3000 apart;
// LoadLatestSave keeps the valid copy with the newer `sequence`. The save
// manager (SaveManager below, the global gSaveManager) holds the loaded
// record at offset 0, followed by two 0x10000-byte work buffers and its own
// state.
//
// Most tables are indexed by a kind of creation (enum SaveKind) and hold 91
// or 90 entries. Slot entries are u16s: low byte = id + 1 (0 = empty), bits
// 0xf000 = flags. Status bytes run 0 (locked) to 3 (complete). Names marked
// unknown have no evidence yet; see the notes per field. Field notes:
// docs/microgame_engine.md, "Save data".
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
#define SAVE_HEADER_SIZE 0x100     // CreationHeader

// The three kinds of creation. GetSaveBlockOffset stores kind 0 in 0x10000-
// byte blocks from 0x120000, kind 1 in 0x2000-byte blocks from 0x920000 and
// kind 2 in 0x3800-byte blocks from 0xa20000; the built-in files are
// G/.../*.GP, R/.../*.RP and M/.../*.MP (GetBuiltinMnPath-2), and
// 0x0202b318 resets kind 1 work data with ClearTrackEntryFlags.
enum SaveKind {
  SAVE_KIND_GAME = 0,     // microgame
  SAVE_KIND_RECORD = 1,   // song
  SAVE_KIND_COMIC = 2,    // manga (.MP)
  SAVE_KINDS = 3
};

// Bits of SaveRecord.flags.
#define SAVE_FLAG_SOUND_MODE 0x1       // sound output setting
#define SAVE_FLAG_100 0x100            // set by UpdateDailyRecords; unknown
#define SAVE_FLAG_COUNTER_REWARDS 0x400  // lifetime counters award items
// The D.I.Y. Data screen's "You've earned all the medals!" message was shown
// (ov010 sets it once all medals are earned, so it shows once).
#define SAVE_FLAG_ALL_MEDALS_SHOWN 0x800
#define SAVE_FLAG_STARTED 0x1000       // guess: record in use (else days reset)
#define SAVE_FLAG_10000 0x10000        // set in ov004; unknown

// Slot entries: low byte = id + 1 (0 = empty), high nibble = flags. An
// entry holds its id only while the flags are clear.
#define SLOT_FLAGS 0xf000
#define SLOT_ID(entry) (((entry) & 255) - 1)
// Flag values seen in LoadCreation and FillEmptyGroupSlots.
#define SLOT_PLACEHOLDER 0xe000    // waits for an id (FillEmptyGroupSlots)
#define SLOT_BUILTIN 0xc000        // id is a built-in file (GetBuiltinMnPath)
#define SLOT_BUILTIN_B 0xb000      // id is a G/B/Bnn.GP file (GetBuiltinGameBPath)
#define SLOT_IDS 128               // ids 0-127 (FindUnusedGroupId)

// Built-in items per kind (itemStatus, obtainedDay): 5 rows of 18.
#define SAVE_ITEMS 90
#define SAVE_ITEM_ROWS 5
#define SAVE_ITEM_ROW 18

// Item status (itemStatus). CountObtainedItems counts 1 and 2;
// IsItemRowObtained wants every item of a row at 1 or 2.
#define ITEM_NONE 0
#define ITEM_OBTAINED 1            // ApplyUnlockRewards grants with this
#define ITEM_DONE 3

// Menu entries (entryStatusPrimary/Secondary). The counts are the four ints
// at gMenuEntryCounts, {32, 8, 4, 16}; these name their indexes.
#define MENU_SECONDARY_TOTAL 0
#define MENU_SECONDARY_ROW 1
#define MENU_PRIMARY_ROW 2
#define MENU_PRIMARY_TOTAL 3
#define ENTRY_LOCKED 0
#define ENTRY_UNLOCKED 1
#define ENTRY_COMPLETE 3

// The ov002 menu entries with scores (menuEntryState, menuEntryScores).
#define MENU_ENTRIES 22
#define MENU_ENTRY_SCORES 3

#define SAVE_UNLOCKS 120           // unlockStage
#define SAVE_COLLECTION 128        // threadOrder, threadStates
#define SAVE_ITEMS_PER_DAY 10      // AddCollectedItem's daily limit (threads added a day)
// SaveRecord.threadStates: the message board's threads (ov009).
#define THREAD_NONE 0              // not on the board
#define THREAD_UNREAD 1            // AddCollectedItem adds a thread with this
#define THREAD_READ 2
#define SAVE_NAME_BYTES 19         // brand, playerName (CreationHeader.brand, .author)
#define SAVE_MEDAL_GAME_NAMES 6    // medalGameNames: medals 30-35
#define SAVE_GAME_NAME_BYTES 25    // a game title: 24 characters and a NUL
#define SAVE_MAX_DAYS 99           // dayCount saturates here
#define SAVE_FRAMES_PER_HOUR 216000  // 60 frames * 3600; editTime thresholds

// Three words copied as one block.
typedef struct ThreeWords {
  unsigned words[3];
} ThreeWords;

typedef struct SaveRecord {
  unsigned version;  // 0x0000: SAVE_VERSION
  unsigned unknown0004;  // 0x0004
  u8 magic[8];  // 0x0008: "DSMIO_S", copied from gSaveMagic at creation
  unsigned unknown0010;  // 0x0010
  unsigned sequence;  // 0x0014: write counter; newer copy wins (8-bit wrap)
  // 0x0018: bank (0 or 1) of each double-buffered 0x10000-byte block at
  // 0x20000 + (block * 2 + bank) * 0x10000; -1 at creation. ToggleSaveBlockBank
  // flips one, WriteChecksummedSaveBlock writes to the new bank.
  signed char blockBank[8];
  u8 unknown0020;  // 0x0020
  u16 unknown0022;  // 0x0022
  u8 unknown0024;  // 0x0024
  u16 saveDay;  // 0x0026: day number of the last save
  // 0x0028: the brand name, typed in the Factory (ov006) and on the first
  // visit to the company (ov004); copied into a creation's header (brand).
  u8 brand[SAVE_NAME_BYTES];
  // 0x003b: the player's name (ov006, ov002's name keyboard); copied into a
  // creation's header (author).
  u8 playerName[SAVE_NAME_BYTES];
  unsigned saveId;  // 0x0050: random value chosen at creation
  u16 createdDay;  // 0x0054: day number at creation
  u8 ownerMac[6];  // 0x0056: console MAC address at creation
  u8 unknown005c[64];  // 0x005c
  u8 unknown009c[12];  // 0x009c
  u8 unknown00a8[600];  // 0x00a8
  u8 unknown0300[950];  // 0x0300
  // 0x06b6: one byte per kind (CountMenuStorageEntries reads 0x6b6 + kind);
  // CollectUnlockedItems awards items while [0] is set.
  u8 unknown06b6;  // 0x06b6
  u8 unknown06b7;  // 0x06b7
  u8 unknown06b8;  // 0x06b8
  // 0x06bc: per kind, kept across a reset. 0x0202b318 adds 1 to [kind] before
  // it resets the work data of that kind (probably creations started);
  // CollectUnlockedItems and UpdateUnlockFlags award items at 1-40.
  ThreeWords lifetimeCounters;
  ThreeWords unknown06c8;  // 0x06c8: per kind; 0x0202b380 adds 1 like the above
  u16 groupPairSlots[3][2];  // 0x06d4: [kind]; slot entries
  u16 groupSlots[3][91];  // 0x06e0: [kind]; slot entries
  u16 extraSlots[30];  // 0x0902: kind 0 only
  u16 smallSlots[3][3];  // 0x093e: [kind]; slot entries
  // 0x0950: [kind][item]: ITEM_* status of built-in item `item` (its ROM file
  // is GetBuiltinMnPath(kind, item)); 90 used, 5 rows of 18.
  u8 itemStatus[3][95];
  u8 entryStatusPrimary[30];  // 0x0a6d: ENTRY_*; 16 used
  // 0x0a8b: [kind][3]. SetSceneRecordProgress writes it; CountMenuStorageEntries
  // compares [kind][0] with 7 or 2, CollectUnlockedItems [0][2] with 9.
  u8 unknown0a8b[3][3];
  u8 entryStatusSecondary[32];  // 0x0a94: ENTRY_*
  // 0x0ab4-0x2649: per-slot tables of kind 0 that follow the order of
  // groupSlots[0]: SwapGroupSlots swaps unknown0ab4, stat0C1E,
  // stat0D88, stat0EF2, recordStatPrimary, stat2154, unknown22be and
  // menuStatPrimary together with the slots; ClearGameSlotTables clears them.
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
  u16 obtainedDay[3][90];  // 0x2866: [kind][item] day the item was obtained
  // 0x2a82: per ov002 menu entry, 0 locked, then 1 or 2 (UnlockFinalMenuEntries,
  // UpdateUnlockRowSprites, UpdateUnlockFlags).
  u8 menuEntryState[MENU_ENTRIES];
  // 0x2a98: three scores per menu entry, shown clamped to 0-999 by
  // ShowEntryScoreDigits (probably the best three); ClearMenuEntryScores clears
  // an entry's; UpdateUnlockFlags tests [0..6][0].
  u16 menuEntryScores[MENU_ENTRIES][MENU_ENTRY_SCORES];
  u8 progressFlags[13];  // 0x2b1c: 0x2b21 and 0x2b22 start at 1
  unsigned flags;  // 0x2b2c: SAVE_FLAG_*
  // 0x2b30-0x2c30: the message board's threads (ov009). AddCollectedItem
  // (CollectUnlockedItems, at most SAVE_ITEMS_PER_DAY a day) appends a
  // thread id to threadOrder and marks it THREAD_UNREAD.
  u8 threadCount;  // 0x2b30: entries of threadOrder, at most 128
  u8 threadOrder[SAVE_COLLECTION];  // 0x2b31: thread ids in the board's list order
  u8 threadStates[SAVE_COLLECTION];  // 0x2bb1: per thread id, THREAD_*
  // 0x2c31: per unlock. UpdateUnlockFlags sets 0 -> 1 when the unlock's
  // condition holds; ApplyUnlockRewards moves 1 or 2 on by 2, and by 2 more
  // when it grants a reward.
  u8 unlockStage[SAVE_UNLOCKS];
  unsigned unknown2cac;  // 0x2cac
  // 0x2cb0: per kind, in frames; UpdateUnlockFlags compares it with 1 to 50
  // hours (probably time spent in that kind's editor).
  ThreeWords editTime;
  unsigned unknown2cbc;  // 0x2cbc: unlock thresholds 10, 20
  unsigned unknown2cc0;  // 0x2cc0: unlock thresholds 1, 5, 10, 20, 30
  unsigned unknown2cc4;  // 0x2cc4: nonzero sets one unlock
  unsigned unknown2cc8;  // 0x2cc8: unlock thresholds 1, 2, 5
  unsigned unknown2ccc;  // 0x2ccc: unlock thresholds 5, 10, 30, 50, 100
  unsigned unknown2cd0;  // 0x2cd0: unlock thresholds 5, 10, 30, 50
  unsigned unknown2cd4;  // 0x2cd4: unlock thresholds 1, 3, 5, 10
  u8 dayCount;  // 0x2cd8: days played, at most 99
  u16 lastDay;  // 0x2cda: day number when last loaded
  // 0x2cdc: six game titles shown by medals 30-35 of the D.I.Y. Data screen
  // (ov010, gMedalGameNames); probably the game that reached each sales mark.
  u8 medalGameNames[SAVE_MEDAL_GAME_NAMES][SAVE_GAME_NAME_BYTES];
  u8 selectedEntry;  // 0x2d72: menu entry selected at load
  u8 unknown2d73[5];  // 0x2d73
  u8 lastMac[6];  // 0x2d78: console MAC address at last save
  u8 itemsToday;  // 0x2d7e: items collected today (limit 10)
  u8 unknown2d7f;  // 0x2d7f
  u8 unknown2d80[637];  // 0x2d80
} SaveRecord;

WWDIY_CHECK(CheckSaveSize, sizeof(SaveRecord) == SAVE_RECORD_SIZE);
WWDIY_CHECK(CheckSaveBanks, OFFSET_OF(SaveRecord, blockBank) == 0x18);
WWDIY_CHECK(CheckSaveCounters, OFFSET_OF(SaveRecord, lifetimeCounters) == 0x6bc);
WWDIY_CHECK(CheckSaveProgress, OFFSET_OF(SaveRecord, unknown0a8b) == 0xa8b);
WWDIY_CHECK(CheckSaveEntryState, OFFSET_OF(SaveRecord, menuEntryState) == 0x2a82);
WWDIY_CHECK(CheckSaveEntryScores, OFFSET_OF(SaveRecord, menuEntryScores) == 0x2a98);
WWDIY_CHECK(CheckSaveFlags, OFFSET_OF(SaveRecord, flags) == 0x2b2c);
WWDIY_CHECK(CheckSaveUnlocks, OFFSET_OF(SaveRecord, unlockStage) == 0x2c31);
WWDIY_CHECK(CheckSaveEditTime, OFFSET_OF(SaveRecord, editTime) == 0x2cb0);
WWDIY_CHECK(CheckSaveDayCount, OFFSET_OF(SaveRecord, dayCount) == 0x2cd8);
WWDIY_CHECK(CheckSaveLastMac, OFFSET_OF(SaveRecord, lastMac) == 0x2d78);

// The first 0x100 bytes of every saved creation (SAVE_HEADER_SIZE). The two
// checksums use ByteChecksum with 0x04, 0x10 and 0x14 zeroed
// (ComputeRecordChecksum, ComputeSaveRecordChecksum).
#define CREATION_VERSION 0x11      // WriteCreationToFreeBlock writes it to both
#define CREATION_STATE_SHIPPED 2   // CreationHeader.state of a shipped job
#define CREATION_DESIGN_SPECIAL 8  // CreationHeader.design
typedef struct CreationHeader {
  u16 version;               // 0x00: IsValidArchiveHeader wants > 0x10
  u16 version2;              // 0x02: likewise
  // 0x04: left out of both checksums. Nonzero: the body is LZ-compressed
  // and this is the packed size including the header; ValidateLoadedCreation
  // unpacks the body (MI_UncompressLZ8, 0x02095860) and clears it.
  unsigned packedSize;
  u8 magic[8];               // 0x08: "DSMIO_S" (gCreationMagic)
  unsigned headerChecksum;   // 0x10: of these 0x100 bytes
  unsigned bodyChecksum;     // 0x14: of the bytes after the header
  // 0x18: BuildGamePreviewTiles seeds the preview runtime with it
  // (ResetMicrogameRuntime); probably set when the creation is made.
  unsigned previewSeed;
  u8 title[SAVE_GAME_NAME_BYTES];  // 0x1c: 24 characters and a NUL
  u8 brand[SAVE_NAME_BYTES];       // 0x35: SaveRecord.brand when made (0x47 cleared)
  u8 author[SAVE_NAME_BYTES];      // 0x48: SaveRecord.playerName (0x5a cleared)
  // 0x5b: the description typed when shipping (ov016), up to 0xa2; 0xa3 is
  // cleared before the text is written.
  u8 description[0xa4 - 0x5b];
  u8 kind;                   // 0xa4: enum SaveKind; GetSaveRecordSize(kind)
  // 0xa5: 0 for the player's own creations; ShipJob (ov015) sets it to
  // CREATION_STATE_SHIPPED. Nonzero fails IsCreationFromThisSave when asked;
  // ov008 resets the statistics of a creation with 1-4 here; the record
  // card shows it as an animation and hides the brand when it is set.
  u8 state;
  // 0xa6: the package's shape (design), 0-7; CREATION_DESIGN_SPECIAL (8)
  // fails IsCreationFromThisSave and draws the special package (CCase).
  u8 design;
  u8 logoStyle;              // 0xa7: the logo style (CCase's sticker), 0-7
  u8 color;                  // 0xa8: the package's colour, 0-7
  u8 logoColor;              // 0xa9: the logo's colour, 0-7
  // 0xaa-0xcd: 0xac is the date CCase shows for a creation not obtained
  // from the shop (GetEntryTextValue).
  u8 unknownAA[0xce - 0xaa];
  // 0xce: probably a record's length in seconds (CCase shows it as minutes
  // and seconds).
  u8 length;
  // 0xcf: four letters, probably the product code on the package: a
  // MesgBCode message picked by the brand, or "wari" for jobs and lessons
  // (ov016 SelectFourCharacterLabel).
  u8 code[4];
  u8 unknownD3[0xda - 0xd3];
  // 0xda: who made it: SaveRecord.ownerMac, .createdDay and .saveId of the
  // save that made it (IsCreationFromThisSave compares them).
  u8 authorMac[6];
  u16 authorCreatedDay;      // 0xe0
  unsigned authorSaveId;     // 0xe4
  // 0xe8: the import setting chosen when shipping (ov016): 0 others may
  // reuse the creation's parts, 1 locked.
  u8 importLock;
  // 0xe9: under gEditLock 2-4 the title cannot be edited while it is set
  // (ov012 IsSceneModeFlagSet_021e9fb8, ov013, ov014).
  u8 titleLock;
  // 0xea: the shop reads its rating here, 0-19 (wwdiy/shop.h).
  u8 unknownEA[0xf0 - 0xea];
  unsigned deviceId[4];      // 0xf0: 16 bytes read through CallIfEnabled(gBackupDevice)
} CreationHeader;

WWDIY_CHECK(CheckHeaderSeed, OFFSET_OF(CreationHeader, previewSeed) == 0x18);
WWDIY_CHECK(CheckHeaderBrand, OFFSET_OF(CreationHeader, brand) == 0x35);
WWDIY_CHECK(CheckHeaderAuthor, OFFSET_OF(CreationHeader, author) == 0x48);
WWDIY_CHECK(CheckHeaderDescription, OFFSET_OF(CreationHeader, description) == 0x5b);
WWDIY_CHECK(CheckHeaderKind, OFFSET_OF(CreationHeader, kind) == 0xa4);
WWDIY_CHECK(CheckHeaderColor, OFFSET_OF(CreationHeader, color) == 0xa8);
WWDIY_CHECK(CheckHeaderLength, OFFSET_OF(CreationHeader, length) == 0xce);
WWDIY_CHECK(CheckHeaderCode, OFFSET_OF(CreationHeader, code) == 0xcf);
WWDIY_CHECK(CheckHeaderImportLock, OFFSET_OF(CreationHeader, importLock) == 0xe8);
WWDIY_CHECK(CheckHeaderMac, OFFSET_OF(CreationHeader, authorMac) == 0xda);
WWDIY_CHECK(CheckHeaderSaveId, OFFSET_OF(CreationHeader, authorSaveId) == 0xe4);
WWDIY_CHECK(CheckHeaderSize, sizeof(CreationHeader) == 0x100);

// What the save manager is waiting for (SaveManager.loadState).
enum SaveLoadState {
  SAVE_LOAD_IDLE = 0,
  SAVE_LOAD_FILE = 1,     // async read of a ROM file (ReadBuiltinCreationFile)
  SAVE_LOAD_CARD = 2,     // card read thread (LoadCreation)
  SAVE_LOAD_THREAD = 3    // worker thread started by UpdateSaveLoad
};

#define SAVE_WORK_BUFFER_SIZE 0x10000
#define SAVE_WORKER_STACK_SIZE 0x1000
#define SAVE_WORKER_PRIORITY 18

// The save manager: the global gSaveManager. Its state starts at
// SAVE_MANAGER_STATE (InitSaveManagerState clears it).
typedef struct SaveManager {
  SaveRecord record;                       // 0x00000
  u8 workBuffers[2][SAVE_WORK_BUFFER_SIZE];  // 0x03000, 0x13000
  // 0x23000: the creation as last saved (header and data; data_021c5d24).
  // Cleared at init; ov012, ov014 and ov015 compare the edited creation with
  // it (AreGamesEqual, AreComicsEqual) to decide whether leaving asks to
  // save, and ov012 passes it to the CopyRecordBlock* copies.
  u8 *savedCopy;
  // 0x23004: one header per slot; LoadCreation (source 2) copies
  // one out.
  CreationHeader headers[91];
  // 0x28b04: the copy (0 or 1) last loaded or written. LoadLatestSave sets
  // it, SwitchSaveCopy moves to the other one, FlushAndWriteSaveChecksum
  // writes the record at copyIndex * 0x3000.
  int copyIndex;
  u8 dirty;                                // 0x28b08: set by ToggleSaveBlockBank
  u8 pad28b09[3];
  int loadKind;                            // 0x28b0c: LoadCreation arguments
  int loadSource;                          // 0x28b10
  int loadIndex;                           // 0x28b14
  int loadState;                           // 0x28b18: enum SaveLoadState
  int unknown28b1c;                        // 0x28b1c
  int writeKind;                           // 0x28b20: SetGroupAndFindUnused
  int freeId;                              // 0x28b24: FindUnusedGroupId result, -1 none
  u8 dayWentBack;                          // 0x28b28: today < SaveRecord.saveDay
  u8 savedLaterElsewhere;                  // 0x28b29: other console, today > saveDay
  u8 pad28b2a[2];
  CreationHeader *writeRecord;             // 0x28b2c: creation (header and data) to write
  int pairSlot[3];                         // 0x28b30: [kind] index into groupPairSlots
  int unknown28b3c[3];                     // 0x28b3c
  int selection[3];                        // 0x28b48: [0] = selectedEntry at load
  int unknown28b54;                        // 0x28b54
  u8 file[0x48];                           // 0x28b58: FSFile
  u8 thread[0xc0];                         // 0x28ba0: OSThread
  u8 threadStack[SAVE_WORKER_STACK_SIZE];  // 0x28c60
} SaveManager;

WWDIY_CHECK(CheckManagerHeaders, OFFSET_OF(SaveManager, headers) == 0x23004);
WWDIY_CHECK(CheckManagerState, OFFSET_OF(SaveManager, copyIndex) == SAVE_MANAGER_STATE);
WWDIY_CHECK(CheckManagerLoadState, OFFSET_OF(SaveManager, loadState) == 0x28b18);
WWDIY_CHECK(CheckManagerFreeId, OFFSET_OF(SaveManager, freeId) == 0x28b24);
WWDIY_CHECK(CheckManagerWriteRecord, OFFSET_OF(SaveManager, writeRecord) == 0x28b2c);
WWDIY_CHECK(CheckManagerSelection, OFFSET_OF(SaveManager, selection) == 0x28b48);
WWDIY_CHECK(CheckManagerFile, OFFSET_OF(SaveManager, file) == 0x28b58);
WWDIY_CHECK(CheckManagerThread, OFFSET_OF(SaveManager, thread) == 0x28ba0);
WWDIY_CHECK(CheckManagerStackTop, sizeof(SaveManager) == 0x29c60);

// The save manager and two addresses inside it that the code loads
// directly, which the build links as symbols of their own (so a source
// must name the same symbol to keep the relocation). Declare them where
// they are used, e.g. `extern SaveManagerHigh gSaveManagerHigh;`.
#define gSaveManager target_021a2d24         // data_021a2d24: SaveManager
#define gSaveMenuEntryState target_021a57a6  // gSaveManager.record.menuEntryState
#define gSaveManagerHigh target_021cad24     // gSaveManager + 0x28000: SaveManagerHigh
#define SAVE_MANAGER_HIGH 0x28000
#define SAVE_MENU_ENTRY_STATE (0x021a57a6 - 0x021a2d24)
// data_021a4d24, gSaveManager + 0x2000: the code reaches the record's last
// fields (progressFlags, flags, unlockStage, selectedEntry) through this
// symbol. Each source declares it with the type it reads it as.
#define gSaveRecord2000 target_021a4d24
#define SAVE_RECORD_2000 0x2000
// data_021c5d24, gSaveManager + 0x23000: SaveManager.savedCopy.
#define gSaveSavedCopy target_021c5d24

// SaveManager from SAVE_MANAGER_HIGH on, the fields reached through
// gSaveManagerHigh.
typedef struct SaveManagerHigh {
  u8 headersEnd[SAVE_MANAGER_STATE - SAVE_MANAGER_HIGH];
  int copyIndex;                           // 0x28b04
  u8 dirty;                                // 0x28b08
  u8 pad28b09[0x28b10 - 0x28b09];
  // 0x28b10: SaveManager.loadSource; ov008 (SaveRecordWithPrompt) reads it
  // here: 0 the creation came from a save slot, 1 from a built-in file.
  int loadSource;
  u8 pad28b14[0x28b2c - 0x28b14];
  // 0x28b2c: SaveManager.writeRecord. The editors keep the game being edited
  // here (data_021cb850 = gSaveManagerHigh + 0xb2c).
  CreationHeader *writeRecord;
  // 0x28b30: SaveManager.pairSlot, [kind] an index into groupPairSlots
  // (ov008, ov013).
  int pairSlot[3];
  u8 pad28b3c[0x28b48 - 0x28b3c];
  // 0x28b48: SaveManager.selection; [0] is SaveRecord.selectedEntry at load.
  // ov016 reads it as the job number - 1 when a job is shipped.
  int selection[3];
  // 0x28b54: an index set outside the save code. ov020 loads the creation
  // at this index of group 8 or 9 in its modes 8 and 9 (LoadPlayRoundGame)
  // and looks it up in data_ov020_021e763c in mode 8.
  int unknown28b54;
} SaveManagerHigh;

WWDIY_CHECK(CheckHighCopyIndex, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, copyIndex) == OFFSET_OF(SaveManager, copyIndex));
WWDIY_CHECK(CheckHighDirty, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, dirty) == OFFSET_OF(SaveManager, dirty));
WWDIY_CHECK(CheckHighLoadSource, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, loadSource) == OFFSET_OF(SaveManager, loadSource));
WWDIY_CHECK(CheckHighPairSlot, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, pairSlot) == OFFSET_OF(SaveManager, pairSlot));
WWDIY_CHECK(CheckHighSelection, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, selection) == OFFSET_OF(SaveManager, selection));
WWDIY_CHECK(CheckHighWriteRecord, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, writeRecord) == OFFSET_OF(SaveManager, writeRecord));
WWDIY_CHECK(CheckHighUnknown28b54, SAVE_MANAGER_HIGH + OFFSET_OF(SaveManagerHigh, unknown28b54) == OFFSET_OF(SaveManager, unknown28b54));
WWDIY_CHECK(CheckMenuEntryStateSymbol, SAVE_MENU_ENTRY_STATE == OFFSET_OF(SaveRecord, menuEntryState));

#endif
