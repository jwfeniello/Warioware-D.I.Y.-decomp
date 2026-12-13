/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupLevelMoveStart main_02023050_usa_LookupMappedPair
#define gTransferLevelMoves target_020b7a3c
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/transfer_worker.h"

#define LEVEL_MOVE_COUNT 4

/* One allowed move between neighbouring levels and the routine that
 * starts it. */
struct LevelMove {
  int from, to;
  TransferCallback start;
};
/* 0x020b7a3c: 0->1 0x02023db0, 1->0 0x02023f70, 1->2 0x02024048,
 * 2->1 0x02024468. */
struct LevelMoves {
  LevelMove entries[LEVEL_MOVE_COUNT];
};
extern "C" {
extern LevelMoves gTransferLevelMoves;
extern TransferCallback gNoCallback;
}

/* The routine that starts the move from level `from` to level `to`, or
 * the empty callback when the two are not neighbours. */
extern "C" TransferCallback LookupLevelMoveStart(TransferWorker *, int from, int to) {
  LevelMoves moves = gTransferLevelMoves;
  for (unsigned i = 0; i < LEVEL_MOVE_COUNT; ++i) {
    if (from == moves.entries[i].from && to == moves.entries[i].to) {
      return moves.entries[i].start;
    }
  }
  return gNoCallback;
}
