/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectTotalCapacity main_02031188_usa_ast
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef int s32;

s32 GetObjectAnimationByte16();  /* (game, object, art): the art's frame count */

/* Returns the number of art blocks all the frames of an object's four arts
 * take: the frame counts times (size + 1)^2 blocks a frame. 0 for an object
 * number out of range. */
u16 GetObjectTotalCapacity(s32 game, s32 object)
{
  s32 size;
  s32 frameCount;
  s32 frames;
  s32 art;
  u16 blocksPerFrame;
  if ((object < 0) || (object >= MICROGAME_OBJECTS))
  {
    return 0U;
  }
  frames = 0;
  art = 0;
  size = ((SavedObject *) (((u8 *) ((object * GAME_OBJECT_RECORD_SIZE) + game)) + GAME_OBJECT_RECORDS))->size;
  size = size + 1;
  blocksPerFrame = size * size;
  do
  {
    frameCount = GetObjectAnimationByte16(game, object, art);
    art += 1;
    frames += frameCount;
  }
  while (art < MICROGAME_ARTS);
  return (u16) (frames * blocksPerFrame);
}
