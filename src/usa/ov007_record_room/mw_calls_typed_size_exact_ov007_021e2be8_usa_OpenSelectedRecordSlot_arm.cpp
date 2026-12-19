/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPlaylistRecord ov007_021e2be8_usa_OpenSelectedRecordSlot
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define StartCreationLoad target_0202bff0
#define CloseSceneFileAndWaitDevice target_0202c1a4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
/* data_021a5d24 is gSaveManager + 0x3000, SaveManager.workBuffers[0]
 * (wwdiy/save.h). */
extern u8 gSaveManager[], gSaveWorkBuffer[];
int StartCreationLoad(void *, void *, int, int, int);
void CloseSceneFileAndWaitDevice(void *, void *);
}

/* Loads the record of playlist entry `index` into the save manager's first
 * work buffer and makes it the loaded record: SAVE_KIND_RECORD (1), from
 * source 1 for a RECORD_SOURCE_BUILTIN bank, number page * 18 + slot.
 * Returns 0 if it cannot be loaded (the previous record stays).
 * The bank's fields are read through a byte offset (bank * 12, the size of
 * RecordBank); player->recordBanks[bank] compiles differently. */
extern "C" int LoadPlaylistRecord(RecordPlayer *player, int index) {
  int bank = player->playlist[index].bank;
  int slot = player->playlist[index].slot;
  long off = bank * 12;
  int builtin = *(int *)((u8 *)player + off + RECORD_PLAYER_BANKS_OFFSET) == RECORD_SOURCE_BUILTIN;
  u8 *dst = gSaveWorkBuffer;
  player->recordLoaded = 1;
  if (!StartCreationLoad(gSaveManager, dst, 1, builtin,
                       *(int *)((u8 *)player + RECORD_PLAYER_BANKS_OFFSET + 4 + off) *
                           RECORD_BANK_SLOTS + slot))
    return 0;
  player->record = (RecordFile *)dst;
  CloseSceneFileAndWaitDevice(gSaveManager, dst);
  return 1;
}
