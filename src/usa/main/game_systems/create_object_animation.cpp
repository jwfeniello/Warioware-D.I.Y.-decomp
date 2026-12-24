#include "wwdiy/saved_microgame.h"

#define MESSAGE_ART_NAME 0x10 /* "ART", the default art name */
#define NEW_ART_RATE 2        /* SavedArt.rate of a new art */

extern "C" {
extern u8 gMessageBank[];
int IsObjectSlotUsed(SavedMicrogame *, int object);
unsigned GetFreeObjectTileCount(SavedMicrogame *);
char *GetMessageString(void *, int);
void CopyNameWithAlternateSuffix(SavedMicrogame *, char *from, u8 *to, int addSuffix);
int IsObjectAnimationNameTaken(SavedMicrogame *, u8 *name, int object, int art);
void SetSavedArtRate(SavedObject *, int art, int rate);
int AppendAnimationFrame(SavedMicrogame *, int object, int art);
}

/* Starts art `art` (0-3) of an object: names it "ART" + a letter that no
 * other art of the object has, gives it rate 2 and one empty frame. Returns
 * 0 when the object does not exist or there are not enough free art blocks
 * for a frame. */
extern "C" int CreateObjectAnimation(SavedMicrogame *game, int object, int art) {
    if (object < 0 || object >= MICROGAME_OBJECTS)
        return 0;
    if (art < 0 || art >= MICROGAME_ARTS)
        return 0;
    if (!IsObjectSlotUsed(game, object))
        return 0;
    int side = game->objects[object].size;
    side++;
    if (GetFreeObjectTileCount(game) < (u16)(side * side))
        return 0;
    CopyNameWithAlternateSuffix(game, GetMessageString(gMessageBank, MESSAGE_ART_NAME),
                                GAME_OBJECT(game, object).arts[art].name, 1);
    for (int tries = 0; tries < MICROGAME_ARTS; ++tries) {
        if (!IsObjectAnimationNameTaken(game, GetObject(game, object)->arts[art].name, object,
                                        art))
            break;
        NextArtNameLetter(GetObject(game, object), art);
    }
    SetSavedArtRate(&game->objects[object], art, NEW_ART_RATE);
    return AppendAnimationFrame(game, object, art);
}
