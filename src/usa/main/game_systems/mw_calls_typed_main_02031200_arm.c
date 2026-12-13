/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectAnimationCapacity main_02031200_usa_ast
#define IsObjectSlotUsed target_02030964
#define HasObjectAnimationFrames target_0203099c
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
#include "wwdiy/microgame_engine.h"


extern int IsObjectSlotUsed();  /* (game, object): the object has art */
extern int HasObjectAnimationFrames();  /* (game, object, art): the art has frames */
extern int GetObjectAnimationByte16();  /* (game, object, art): the art's frame count */

/* Returns the number of art blocks the frames of one art take: frame count
 * times (size + 1)^2 blocks a frame, cut to 16 bits; 0 if the object or the
 * art has nothing. */
unsigned GetObjectAnimationCapacity(int game, int object, int art)
{
  u8 size;
  int result;
  int side;
  result = IsObjectSlotUsed(game, object);
  if (result == 0)
  {
    return 0;
  }
  result = HasObjectAnimationFrames(game, object, art);
  if (result == 0)
  {
    return 0;
  }
  size = ((SavedObject *) (((object * GAME_OBJECT_RECORD_SIZE) + game) + GAME_OBJECT_RECORDS))->size;
  result = GetObjectAnimationByte16(game, object, art);
  side = size;
  side = side + 1;
  return (result * ((side * side) & 0xffffU)) & 0xffff;
}
