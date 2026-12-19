/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapGroupSlots main_02028a3c_usa_control
#define SwapGameFigures target_02028b58
/* NAMES END */
#include "wwdiy/save.h"

void SwapGameFigures(u16 *, u16 *);

#define SWAP(table) SwapGameFigures(&save->table[a], &save->table[b])

/* Swaps slots `a` and `b` of kind `kind`: their slot entries, and for games
 * also every per-slot table that follows the slot order. */
void SwapGroupSlots(SaveRecord *save, unsigned kind, u8 a, u8 b)
{
  int i;
  int j;  /* a second counter: reusing i compiles differently */

  SWAP(groupSlots[kind]);
  switch (kind)
  {
    case SAVE_KIND_RECORD:
    case SAVE_KIND_COMIC:
      return;

    case SAVE_KIND_GAME:
      SWAP(unknown0ab4);
      SWAP(totalSales);
      SWAP(salesToday);
      SWAP(salesYesterday);
      for (i = 0; i < 12; i++)
        SwapGameFigures(&save->weeklySales[a][i], &save->weeklySales[b][i]);
      SWAP(salesLastWeek);
      SWAP(salesThisWeek);
      for (j = 0; j < 3; j++)
        SwapGameFigures(&save->bestScores[a][j], &save->bestScores[b][j]);
      return;

    default: break;
  }
}
