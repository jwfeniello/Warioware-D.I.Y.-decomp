/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteObjectArt main_02030328_usa_ClearGameObject
#define IsObjectSlotUsed target_02030964
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// func_02031728: packs the frames of every art to the front of the art
// blocks (proposed CompactObjectArtBlocks).
#define CompactObjectArtBlocks target_02031728
extern "C" {
int IsObjectSlotUsed(u8 *, int), GetObjectArtFrameCount(u8 *, int, int);
void CompactObjectArtBlocks(u8 *game);
}
// Byte `field` of the record of `object`, at its offset within the game.
#define OBJECT_BYTE(game, object, field) \
  ((game) + (object) * GAME_OBJECT_RECORD_SIZE)[GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, field)]

// Deletes the art of an object: clears its `used` flag, the frame count of
// its four arts and its place over the background, then packs the art
// blocks of the remaining frames together. Returns 0 if the object had no art.
extern "C" int DeleteObjectArt(u8 *game, int object) {
  if (!IsObjectSlotUsed(game, object))
    return 0;
  u8 *entry = game + object * GAME_OBJECT_RECORD_SIZE;
  int i;
  entry[GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, used)] = 0;
  // arts[i].frameCount; the art index goes into the base address, as
  // OBJECT_BYTE(game, object, arts[i].frameCount) compiles differently.
  for (i = 0; i < MICROGAME_ARTS; i++)
    OBJECT_BYTE(game + i * (int)sizeof(SavedArt), object, arts[0].frameCount) = 0;
  OBJECT_BYTE(game, object, stageOffsetX) = 0;
  OBJECT_BYTE(game, object, stageOffsetY) = 0;
  CompactObjectArtBlocks(game);
  return 1;
}
