/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateObjectAnimation main_0202ed94_usa_CreateObjectAnimation
#define gMessageBank target_021a2760
#define IsObjectSlotUsed target_02030964
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define CopyNameWithAlternateSuffix target_02031a70
#define IsObjectAnimationNameTaken target_020318e8
#define Strlen_020ab40c target_020ab40c
#define SetSavedArtRate target_0202e5d4
#define AppendAnimationFrame target_0202eed8
/* NAMES END */
#include "wwdiy/saved_game_view.h"

#define MESSAGE_ART_NAME 0x10 /* "ART", the default art name */
#define NEW_ART_RATE 2        /* SavedArt.rate of a new art */

extern "C" {
extern u8 gMessageBank[];
int IsObjectSlotUsed(SavedGameView *, int object);
unsigned GetFreeObjectTileCount(SavedGameView *);
const char *GetMessageString(void *, int);
void CopyNameWithAlternateSuffix(SavedGameView *, const char *from, char *to, int addSuffix);
int IsObjectAnimationNameTaken(SavedGameView *, char *name, int object, int art),
    Strlen_020ab40c(const char *);
void SetSavedArtRate(SavedObjectView *, int art, int rate);
int AppendAnimationFrame(SavedGameView *, int object, int art);
}

/* Starts art `art` (0-3) of an object: names it "ART" + a letter that no
 * other art of the object has, gives it rate 2 and one empty frame. Returns
 * 0 when the object does not exist or there are not enough free art blocks
 * for a frame. The volatile parameters only keep the retail stack layout. */
extern "C" int CreateObjectAnimation(SavedGameView *game, int volatile object,
                                     int volatile art) {
    if (object < 0 || object >= MICROGAME_OBJECTS)
        return 0;
    if (art < 0 || art >= MICROGAME_ARTS)
        return 0;
    if (!IsObjectSlotUsed(game, object))
        return 0;
    SavedObjectView *record = &game->objects[object];
    unsigned side = record->size + 1;
    if (GetFreeObjectTileCount(game) < (u16)(side * side))
        return 0;
    SavedArtView *savedArt = &record->arts[art];
    CopyNameWithAlternateSuffix(game, GetMessageString(gMessageBank, MESSAGE_ART_NAME),
                                savedArt->name, 1);
    {
        int tries = 0;
        for (;;) {
            if (!(tries < MICROGAME_ARTS))
                break;
            if (!IsObjectAnimationNameTaken(game, savedArt->name, object, art))
                break;
            savedArt->name[Strlen_020ab40c(savedArt->name) - 1]++; /* the next letter */
            ++tries;
        }
    }
    SetSavedArtRate(record, art, NEW_ART_RATE);
    return AppendAnimationFrame(game, object, art);
}
