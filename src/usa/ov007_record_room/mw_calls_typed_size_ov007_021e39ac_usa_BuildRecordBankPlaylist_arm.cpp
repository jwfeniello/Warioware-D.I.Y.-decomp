/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRecordBankPlaylist ov007_021e39ac_usa_BuildRecordBankPlaylist
#define SizeRecordListScrollThumb target_021e3b00
/* NAMES END */
#include "wwdiy/record_player.h"
extern "C" void SizeRecordListScrollThumb(RecordPlayer *);

/* Fills the playlist with the records of bank `group` - 1, or for
 * RECORD_ALL_BANKS with those of every shown bank in bank row order, then
 * sets the list's scroll range and sizes the scroll thumb. */
extern "C" void BuildRecordBankPlaylist(RecordPlayer *player, int group) {
  player->playlistCount = 0;
  if (group == RECORD_ALL_BANKS) {
    for (int order = 0; order < RECORD_BANKS; order++) {
      for (int bank = 0; bank < RECORD_BANKS; bank++) {
        if (order == player->recordBanks[bank].position) {
          for (int slot = 0; slot < RECORD_BANK_SLOTS; slot++) {
            if (player->slots[bank][slot].present) {
              player->playlist[player->playlistCount].bank = bank;
              player->playlist[player->playlistCount].slot = slot;
              player->playlistCount++;
            }
          }
          break;
        }
      }
    }
  } else {
    int bank = group - 1;
    for (int slot = 0; slot < RECORD_BANK_SLOTS; slot++) {
      if (player->slots[bank][slot].present) {
        player->playlist[player->playlistCount].bank = bank;
        player->playlist[player->playlistCount].slot = slot;
        player->playlistCount++;
      }
    }
  }
  player->scrollMax = (player->playlistCount - RECORD_VISIBLE_ROWS) * RECORD_ROW_HEIGHT;
  if (player->scrollMax < 0)
    player->scrollMax = 0;
  SizeRecordListScrollThumb(player);
}
