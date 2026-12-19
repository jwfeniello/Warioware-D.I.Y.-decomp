/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDisplaySpriteFrame main_02032f98_usa_context
#define UpdateDisplaySpriteFrame target_02033140
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void UpdateDisplaySpriteFrame();

/* Makes an object's sprite show frame `frame` of art `art` of the game; art -1
 * hides it. */
void SetDisplaySpriteFrame(DisplaySprite *sprite, u8 *game, int object, int art, int frame) {
    signed char shown;

    sprite->game = game;
    sprite->object = object;
    sprite->art = art;
    sprite->frame = frame;
    UpdateDisplaySpriteFrame(sprite);   /* finds the frame's art block */
    shown = 0;
    sprite->elapsed = 0;
    if (art != -1) {
        shown = 1;
    }
    sprite->shown = shown;
}
