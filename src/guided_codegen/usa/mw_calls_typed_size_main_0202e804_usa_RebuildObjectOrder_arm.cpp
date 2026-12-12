/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RebuildObjectOrder main_0202e804_usa_RebuildObjectOrder
#define CountActiveMicrogameObjects target_020313b4
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define MemClear target_020b68d0
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef signed char s8;
extern "C" {
int CountActiveMicrogameObjects(s8 *), IsObjectSlotUsed(s8 *, int),
    IsObjectRuleSlotUsed(s8 *, int, int);
}
extern "C" void MemClear(s8 *, int);

// Rebuilds the object order (GAME_OBJECT_ORDER) of a game: each object's
// place in the old order is kept in GAME_OBJECT_RANK, then the order is
// refilled with the objects that exist (art and a start rule) by rank, so
// that removed objects drop out. Returns 1 when the order did not change.
extern "C" int RebuildObjectOrder(s8 *game) {
  s8 old[MICROGAME_OBJECTS];
  MemClear(old, MICROGAME_OBJECTS);
  int i, rank, object, count;
  for (i = 0; i < MICROGAME_OBJECTS; i++)
    old[i] = game[GAME_OBJECT_ORDER + i];
  for (i = 0; i < MICROGAME_OBJECTS; i++)
    game[GAME_OBJECT_RANK + i] = 0;
  for (i = 0; i < CountActiveMicrogameObjects(game); i++)
    game[GAME_OBJECT_RANK + game[GAME_OBJECT_ORDER + i]] = i;
  for (i = 0; i < MICROGAME_OBJECTS; i++)
    game[GAME_OBJECT_ORDER + i] = 0;
  rank = 0;
  count = 0;
  for (; rank < MICROGAME_OBJECTS; rank++)
    for (object = 0; object < MICROGAME_OBJECTS; object++) {
      if (IsObjectSlotUsed(game, object) && IsObjectRuleSlotUsed(game, object, 0) &&
          rank == game[GAME_OBJECT_RANK + object])
        game[GAME_OBJECT_ORDER + count++] = object;
    }
  for (i = 0; i < CountActiveMicrogameObjects(game); i++)
    if (old[i] != game[GAME_OBJECT_ORDER + i])
      return 0;
  return 1;
}
