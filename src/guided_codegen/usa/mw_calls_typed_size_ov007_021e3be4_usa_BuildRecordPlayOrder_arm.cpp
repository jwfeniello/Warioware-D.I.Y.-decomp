/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRecordPlayOrder ov007_021e3be4_usa_BuildRecordPlayOrder
#define CopyWordPair_021e16f4 target_021e16f4
#define gRandom target_01ffe200
#define BuildRecordBankPlaylist target_021e39ac
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gRandom[];
void BuildRecordBankPlaylist(RecordPlayer *, int),
    CopyWordPair_021e16f4(RecordEntry *, RecordEntry *);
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
      CopyWordPair_021e16f4(a, b);
      CopyWordPair_021e16f4(b, &tmp);
    }
  }
}
