/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AssignVisibleRecordRows ov007_021e3360_usa_AssignVisibleRecordRows
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;

/* Assigns the six row widgets to the list positions from scroll / 16 on: a
 * widget that already shows one of them keeps it, the others take the
 * remaining positions in order. */
extern "C" void AssignVisibleRecordRows(RecordPlayer *player) {
  u8 used[RECORD_ROW_WIDGETS], bound[RECORD_ROW_WIDGETS];
  player->firstRow = player->scroll / RECORD_ROW_HEIGHT;
  for (int i = 0; i < RECORD_ROW_WIDGETS; i++) {
    used[i] = 0;
    bound[i] = 0;
  }
  for (int i = 0; i < RECORD_ROW_WIDGETS; i++) {
    int row = player->rowItems[i] - player->firstRow;
    if (row >= 0 && row < RECORD_ROW_WIDGETS && !used[row]) {
      used[row] = 1;
      bound[i] = 1;
    }
  }
  for (int j = 0; j < RECORD_ROW_WIDGETS; j++) {
    if (used[j])
      continue;
    for (int i = 0; i < RECORD_ROW_WIDGETS; i++) {
      if (bound[i])
        continue;
      player->rowItems[i] = player->firstRow + j;
      used[j] = 1;
      bound[i] = 1;
      break;
    }
  }
}
