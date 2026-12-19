/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpritePulse main_0200fc9c_usa_recovered_types
#define __dynamic_cast target_020b6384
#define UpdateSpriteImageMatrix target_0200a90c
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

void UpdateSpriteImageMatrix(SpriteImage *image);
/* The typeinfo objects of CDisplayObject and CSprite (__dynamic_cast). */
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCSprite;
extern DisplaySpriteControl *__dynamic_cast(DisplayObject *object, int *from, int *to, int hint);

/* Frames of the pulse, in 20.12 timer units. */
#define PULSE_GROW 0x10000         /* 16 frames */
#define PULSE_SHRINK 0x18000       /* 24 */
#define PULSE_PERIOD 0x20000       /* 32 */

/* The pulse ConfigureWidgetPriority starts, a step callback (receiver,
 * object): when the object is a CSprite, sets the image's scale from the
 * object's timer: from 1.0 up to 1.5 over the first 16 frames, then down
 * along a parabola to 1.375 at frame 24, unchanged after that; from frame
 * 32 the timer starts again. The signed divisions (by 32, 4096 and 128)
 * are written as shifts with rounding; plain divisions compile
 * differently. */
void UpdateSpritePulse(void *receiver, DisplayObject *object) {
    DisplaySpriteControl *sprite;
    int time;
    int scale;
    int fromPeak;
    int squared;

    sprite = (DisplaySpriteControl *) object;
    if (object != 0) {
        sprite = __dynamic_cast(object, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (sprite == 0) {
        return;
    }
    time = object->timer;
    if (time <= PULSE_GROW) {
        scale = ((int) (time + ((unsigned int) (time >> 4) >> 0x1B)) >> 5) + 0x1000;
        SPRITE_IMAGE(sprite)->scaleX = scale;
        SPRITE_IMAGE(sprite)->scaleY = scale;
    } else if (time <= PULSE_SHRINK) {
        fromPeak = time - PULSE_GROW;
        squared = fromPeak * fromPeak;
        squared = (int) (squared + ((unsigned int) (squared >> 0xB) >> 0x14)) >> 0xC;
        scale = 0x1800 - ((int) (squared + ((unsigned int) (squared >> 6) >> 0x19)) >> 7);
        SPRITE_IMAGE(sprite)->scaleX = scale;
        SPRITE_IMAGE(sprite)->scaleY = scale;
    } else if (time >= PULSE_PERIOD) {
        object->timer = time - PULSE_PERIOD;
    }
    UpdateSpriteImageMatrix(SPRITE_IMAGE(sprite));
}
