/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCenterSprite ov005_022017e8_usa_m2c_globals_sweep_sp2p4_natural
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned short u16;
typedef short s16;
/* Per sprite set: its file name (CenterOT ...), the tile where its graphics
 * start and its VRAM target. */
typedef struct SpriteSetPlace {
    const char *name;
    u16 firstTile;
    s16 target;
} SpriteSetPlace;
#define gSpriteSetPlaces target_02203aac
extern SpriteSetPlace gSpriteSetPlaces[];
void AddDisplayChild(void *list, void *child);
void SetSpriteAnimParams(void *, int cells, int animations, int firstTile);

/* Gives a sprite the graphics of one of the six sprite sets (enum
 * CenterSpriteSetIndex) and attaches it to `list`, if one is given. */
void LoadCenterSprite(CenterScene *scene, int set, MenuSprite *sprite, void *list) {
    CenterScene *shifted;              /* the scene moved by `set` sets, so that [0] is the set */
    SpriteSetPlace *place;

    shifted = (void *) scene + (set * (int) sizeof(CenterSpriteSet));
    place = &gSpriteSetPlaces[set];
    SetSpriteAnimParams(sprite, shifted->spriteSets[0].cells, shifted->spriteSets[0].animations, (int) place->firstTile);
    sprite->target = (s16) (place->target | 8);
    if (list == 0) {
        return;
    }
    AddDisplayChild(list, sprite);
}
