#include "wwdiy/record_player.h"
extern "C" {
void ShowButtonStateAndPlaySound(void *, void *, int, int, int),
    BuildRecordPlayOrder(RecordPlayer *, unsigned char),
    ScrollSelectedRecordIntoView(RecordPlayer *), PlaySoundEffect(void *, int);
}

/* Press handler of the shuffle button: toggles shuffle, builds the play
 * order again and keeps the record that was current selected in it. */
extern "C" void ToggleRecordShuffle(RecordPlayer *player, RecordSprite *button) {
  RecordEntry keep = player->playlist[player->order[player->current]];
  if (player->shuffle) {
    ShowButtonStateAndPlaySound(player, button, 0, 2, 0);
    player->shuffle = 0;
  } else {
    ShowButtonStateAndPlaySound(player, button, 0, 1, 0);
    player->shuffle = 1;
  }
  BuildRecordPlayOrder(player, player->shuffle);
  for (int i = 0; i < player->playlistCount; i++) {
    if (keep.bank == player->playlist[player->order[i]].bank &&
        keep.slot == player->playlist[player->order[i]].slot)
      player->current = i;
  }
  ScrollSelectedRecordIntoView(player);
  if (player->shuffle)
    PlaySoundEffect(player->sound, RECORD_SOUND_ON);
  else
    PlaySoundEffect(player->sound, RECORD_SOUND_OFF);
}
