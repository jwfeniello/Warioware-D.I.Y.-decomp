/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetObjectArtRate main_02031070_usa_m2c
#define GetFreeObjectTileCount main_0203135c_usa_m2c
#define GetObjectInOrder main_02031618_usa_m2c
#define SetGameObjectOrder main_020315fc_usa_m2c
#define GetObjectRule main_02031590_usa_m2c
#define IsObjectSlotUsed target_02030964
#define SetSavedArtRate target_0202e5d4
#define FindEndOfObjectTiles target_020312bc
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void SetSavedArtRate();
int FindEndOfObjectTiles();
int IsObjectSlotUsed();

#define GAME_OBJECT(game, object) (&((SavedObject *)((game) + GAME_OBJECT_RECORDS))[object])

/* Sets the speed (SavedArt.rate) of an object's art. */
void SetObjectArtRate(u8 *game, int object, int art, int rate) {
    if (object < 0) {
        return;
    }
    if (object >= MICROGAME_OBJECTS) {
        return;
    }
    SetSavedArtRate(GAME_OBJECT(game, object), art, rate);
}

/* The art blocks of a game still free for new frames. */
u16 GetFreeObjectTileCount(void) {
    unsigned int used;

    used = FindEndOfObjectTiles();         /* (game), still in its register */
    if (used >= GAME_ART_BLOCK_COUNT) {
        return 0;
    }
    return GAME_ART_BLOCK_COUNT - used;
}

/* The object at place `place` of the object order (front first), or -1 when
 * the place is empty or its object does not exist. */
signed char GetObjectInOrder(u8 *game, int place) {
    int valid;
    signed char object;

    if ((place < 0) || (place >= MICROGAME_OBJECTS)) {
        return -1;
    }
    object = ((signed char *)(game + place))[GAME_OBJECT_ORDER];
    valid = 0;
    if (((int)object >= 0) && ((int)object < MICROGAME_OBJECTS)) {
        valid = 1;
    }
    if (valid == 0) {
        return -1;
    }
    if (IsObjectSlotUsed(game, (int)object) == 0) {
        object = -1;
    }
    return object;
}

/* Puts an object at place `place` of the object order. */
void SetGameObjectOrder(u8 *game, int place, signed char object) {
    if (place < 0) {
        return;
    }
    if (place < MICROGAME_OBJECTS) {
        (game + place)[GAME_OBJECT_ORDER] = object;
    }
}

/* The saved rule `rule` of an object; null when the object does not exist. */
SavedRule *GetObjectRule(u8 *game, int object, int rule) {
    if (IsObjectSlotUsed() == 0) {         /* (game, object), still in their registers */
        return 0;
    }
    if ((rule >= 0) && (rule < MICROGAME_RULES)) {
        return &((SavedRules *)(game + GAME_RULES))->objects[object].rules[rule];
    }
    return 0;
}
