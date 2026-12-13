/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectInWinConditions main_02030d60_usa_ast
#define ReadRuleBits target_0202d690
/* NAMES END */
#include "wwdiy/microgame.h"

extern unsigned int ReadRuleBits();

/* Returns 1 when a win condition of any group names `object` (bits 4-7 of
 * the byte; see WinCondition), looking at each group up to its first empty
 * slot. Addresses are computed in ints, as generated. */
int IsObjectInWinConditions(int game, int object)
{
  int group;
  int winConditions;
  int groupAddress;
  int slot;
  unsigned int kind;
  unsigned int conditionObject;
  group = 0;
  winConditions = game;
  winConditions = winConditions + GAME_WIN_CONDITIONS;
  while (group < 6)
  {
    for (slot = 0; slot < 6; ++slot)
    {
      groupAddress = winConditions + (6 * group);
      kind = ReadRuleBits(groupAddress + slot, RULE_KIND_BIT, RULE_KIND_WIDTH);
      conditionObject = ReadRuleBits(groupAddress + slot, 4, 4);
      if (kind == 0)
      {
        break;
      }
      if (object == conditionObject)
      {
        return 1;
      }
    }

    ++group;
  }

  return 0;
}
