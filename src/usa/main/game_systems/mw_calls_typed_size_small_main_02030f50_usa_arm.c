/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindFirstObjectArt main_02030f50_usa_call
#define GetObjectSize main_02030fec_usa_call
#define IsObjectSlotUsed target_02030964
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
#include "wwdiy/microgame_engine.h"

int IsObjectSlotUsed(u8 *game, int object);
int GetObjectArtFrameCount(u8 *game, int object, int art);

#define GAME_OBJECT(game, object) (&((SavedObject *)((game) + GAME_OBJECT_RECORDS))[object])

/* An object's first art that has a picture, or -1 when there is none: the art
 * the editors show the object with. */
int FindFirstObjectArt(u8 *game, int object)
{
    int art;

    for (art = 0; art < MICROGAME_ARTS; ++art) {
        if (GetObjectArtFrameCount(game, object, art) != 0) {
            return art;
        }
    }
    return -1;
}

/* The size of an object's art: (size + 1) * 16 pixels square. 0 as well when
 * the object does not exist. */
int GetObjectSize(u8 *game, int object)
{
    if (IsObjectSlotUsed(game, object)) {
        return GAME_OBJECT(game, object)->size;
    }
    return 0;
}
