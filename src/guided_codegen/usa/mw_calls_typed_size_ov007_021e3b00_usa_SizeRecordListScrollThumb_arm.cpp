/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizeRecordListScrollThumb ov007_021e3b00_usa_SizeRecordListScrollThumb
/* NAMES END */
#include "wwdiy/record_player.h"

/* Sizes the scroll thumb for the playlist: its height is 8 + 64 times the
 * visible share of the list (all of it up to 5 records), drawn with
 * height / 8 + 1 pieces of 8 pixels (the last one shorter); unused pieces
 * repeat the last one's y. Sets the range the thumb moves over. */
extern "C" void SizeRecordListScrollThumb(RecordPlayer *player) {
  int count = player->playlistCount;
  int ratio = (count <= RECORD_VISIBLE_ROWS ? 4096 : (RECORD_VISIBLE_ROWS << 12) / count);
  int height = (ratio * 64) / 4096 + RECORD_THUMB_PIECE;
  player->thumbHeight = height;
  player->thumbPieces = height / RECORD_THUMB_PIECE;
  int left = player->thumbHeight;
  for (int i = 0; i < player->thumbPieces + 1; i++) {
    if (left >= RECORD_THUMB_PIECE)
      player->thumbPieceY[i] = i * RECORD_THUMB_PIECE + RECORD_THUMB_TOP;
    else
      player->thumbPieceY[i] = left + RECORD_THUMB_TOP + (i - 1) * RECORD_THUMB_PIECE;
    left -= RECORD_THUMB_PIECE;
  }
  for (int i = player->thumbPieces + 1; i < RECORD_THUMB_PIECES; i++)
    player->thumbPieceY[i] = player->thumbPieceY[player->thumbPieces];
  player->thumbRange = RECORD_THUMB_BOTTOM - (player->thumbPieceY[RECORD_THUMB_PIECES - 1] + 2);
}
