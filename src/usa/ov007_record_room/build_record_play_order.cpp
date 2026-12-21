#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gRandom[];
void BuildRecordBankPlaylist(RecordPlayer *, int),
    CopyRecordEntry(RecordEntry *, RecordEntry *);
int RandomRangeInclusive_01ff80b4(void *, int, int);
}

/* Builds the play order: the identity, over a fresh playlist of the selected
 * bank. With `shuffle` set the playlist itself is shuffled, swapping each
 * entry with a random one. */
extern "C" void BuildRecordPlayOrder(RecordPlayer *player, u8 shuffle) {
  for (int i = 0; i < RECORD_PLAYLIST_MAX; i++)
    player->order[i] = i;
  BuildRecordBankPlaylist(player, player->selectedBank);
  if (shuffle) {
    for (int i = 0; i < player->playlistCount; i++) {
      int idx = RandomRangeInclusive_01ff80b4(gRandom, 0, player->playlistCount - 1);
      /* Written as byte offsets and pointer arithmetic, as the retail code
       * computes them; &player->playlist[i] compiles differently. */
      RecordEntry *a = (RecordEntry *)((u8 *)player + i * sizeof(RecordEntry) +
                                       RECORD_PLAYER_PLAYLIST_OFFSET);
      RecordEntry *b = (RecordEntry *)((u8 *)player + RECORD_PLAYER_PLAYLIST_OFFSET) + idx;
      RecordEntry tmp = *a;
      CopyRecordEntry(a, b);
      CopyRecordEntry(b, &tmp);
    }
  }
}
