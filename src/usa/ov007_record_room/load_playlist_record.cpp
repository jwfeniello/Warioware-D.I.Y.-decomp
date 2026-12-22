typedef unsigned char u8;
#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
extern "C" {
void FinishCreationLoad(void *, void *);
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
  FinishCreationLoad(gSaveManager, dst);
  return 1;
}
