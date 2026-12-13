/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapGroupSlots main_02028a3c_usa_control
#define SwapHalfwords_02028b58 target_02028b58
/* NAMES END */
#include "wwdiy/save.h"

void SwapHalfwords_02028b58(u16 *, u16 *);

#define SWAP(table) SwapHalfwords_02028b58(&save->table[a], &save->table[b])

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
      SWAP(stat0C1E);
      SWAP(stat0D88);
      SWAP(stat0EF2);
      for (i = 0; i < 12; i++)
        SwapHalfwords_02028b58(&save->recordStatPrimary[a][i], &save->recordStatPrimary[b][i]);
      SWAP(stat2154);
      SWAP(unknown22be);
      for (j = 0; j < 3; j++)
        SwapHalfwords_02028b58(&save->menuStatPrimary[a][j], &save->menuStatPrimary[b][j]);
      return;

    default: break;
  }
}
