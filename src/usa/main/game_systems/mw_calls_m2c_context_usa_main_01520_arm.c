/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDisplaySpriteFrame main_02032f98_usa_context
#define UpdateObjectAnimationRecord target_02033140
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void UpdateObjectAnimationRecord();

/* Makes an object's sprite show frame `frame` of art `art` of the game; art -1
 * hides it. */
void SetDisplaySpriteFrame(DisplaySprite *sprite, u8 *game, int object, int art, int frame) {
    signed char shown;

    sprite->game = game;
    sprite->object = object;
    sprite->art = art;
    sprite->frame = frame;
    UpdateObjectAnimationRecord(sprite);   /* finds the frame's art block */
    shown = 0;
    sprite->elapsed = 0;
    if (art != -1) {
        shown = 1;
    }
    sprite->shown = shown;
}
