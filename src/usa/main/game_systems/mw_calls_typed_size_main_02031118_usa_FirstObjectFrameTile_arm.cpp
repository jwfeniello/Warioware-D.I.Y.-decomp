/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FirstObjectFrameTile main_02031118_usa_FirstObjectFrameTile
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// Byte `field` of art `art` of object `object`, read at the combined offset
// within the game, as generated.
#define ART_BYTE(game, object, art, field)                                          \
  ((game) + (object) * GAME_OBJECT_RECORD_SIZE + (art) * (int)sizeof(SavedArt))     \
      [GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, arts[0].field)]

// Returns the first art block of frame 0 of the object's first art that has
// frames, or -1 when it has none.
extern "C" int FirstObjectFrameTile(u8 *game, int object) {
  if (object < 0 || object >= MICROGAME_OBJECTS)
    return -1;
  for (int art = 0; art < MICROGAME_ARTS; art++) {
    if (ART_BYTE(game, object, art, frameCount))
      return ART_BYTE(game, object, art, frameTiles[0]);
  }
  return -1;
}
