/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyGameObjectOrder main_02030260_usa_typed
#define GetObjectArtName main_02031018_usa_typed
#define IsSpritePixelHit main_02032d90_usa_typed
#define IsObjectSlotUsed target_02030964
#define IsSpritePixelOpaque target_02032e90
/* NAMES END */
#include "wwdiy/microgame_engine.h"

int IsObjectSlotUsed(u8 *game, int object);
int IsSpritePixelOpaque(DisplaySprite *sprite, int x, int y);

/* Copies the object order (who is in front of whom) of another game. */
int CopyGameObjectOrder(u8 *game, const u8 *source)
{
    int i;

    if (source == 0) {
        return 0;
    }
    for (i = 0; i < MICROGAME_OBJECTS; ++i) {
        signed char object = ((const signed char *)(source + i))[GAME_OBJECT_ORDER];

        (game + i)[GAME_OBJECT_ORDER] = object;
    }
    return 1;
}

#define ART_NAME_OFFSET (GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, arts[0].name))
#define ART_NAME_BYTES 19                  /* 18 and the NUL, SavedArt.reserved18[0] */

/* The name of an object's art, with its end made sure of; null when the object
 * does not exist. */
u8 *GetObjectArtName(u8 *game, int object, int art)
{
    if (IsObjectSlotUsed(game, object) == 0) {
        return 0;
    }
    (game + object * GAME_OBJECT_RECORD_SIZE + art * (int)sizeof(SavedArt))[ART_NAME_OFFSET + ART_NAME_BYTES - 1] = 0;
    return game + ART_NAME_OFFSET + object * GAME_OBJECT_RECORD_SIZE + art * (int)sizeof(SavedArt);
}

/* CPetitObject's vtable slot 10: whether a point, relative to the sprite's
 * centre, is on the object's picture. While unknownDC is 1, as it is at
 * construction, its whole square counts, else only the drawn pixels. */
int IsSpritePixelHit(DisplaySprite *sprite, int x, int y)
{
    int width;
    int left;
    int top;

    if (sprite->game == 0) {
        return 0;
    }
    if (sprite->shown == 0) {
        return 0;
    }
    width = 16 * (sprite->size + 1);
    left = (short)(x + width / 2);
    top = (short)(y + width / 2);
    if (left < 0) {
        return 0;
    }
    if (left >= width) {
        return 0;
    }
    if (top < 0) {
        return 0;
    }
    if (top >= width) {
        return 0;
    }
    if (sprite->unknownDC == 1) {
        return 1;
    }
    return IsSpritePixelOpaque(sprite, left, top);
}
