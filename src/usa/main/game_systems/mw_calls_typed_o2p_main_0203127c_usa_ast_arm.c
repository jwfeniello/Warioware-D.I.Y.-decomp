/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectFrameTileCount main_0203127c_usa_ast
#define IsObjectSlotUsed target_02030964
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern int IsObjectSlotUsed();

/* The size byte of an object's record, at its offset within the game. */
#define OBJECT_SIZE_BYTE(game, object) \
  (*((u8 *) ((((object) * GAME_OBJECT_RECORD_SIZE) + (game)) + GAME_OBJECT_RECORDS)))

/* Returns the number of art blocks (16 x 16 pixels) in one frame of an
 * object: (size + 1)^2 for art (size + 1) * 16 pixels square; 0 if the
 * object has no art. */
u16 GetObjectFrameTileCount(int game, int object)
{
  short side;
  int used;
  used = IsObjectSlotUsed(game, object);
  if (used == 0)
  {
    return 0;
  }
  side = OBJECT_SIZE_BYTE(game, object);
  return (side + 1) * (OBJECT_SIZE_BYTE(game, object) + 1);
}
