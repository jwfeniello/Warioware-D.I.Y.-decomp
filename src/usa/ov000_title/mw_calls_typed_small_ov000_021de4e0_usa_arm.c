/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTitleCaption ov000_021de4e0_usa_call
#define MoveTitleSprite ov000_021e0834_usa
#define SetBothScreensBrightness ov000_021e1244_usa
#define ConstructDisplayContainer target_0200fe84
/* NAMES END */
#include "wwdiy/title_screen.h"

/* CActiveMessage's vtable (gActiveMessageVtable). */
#define gActiveMessageVtable target_020c07b4
extern int gActiveMessageVtable;
void ConstructDisplayContainer(TitleCaption *caption);

/* Constructor of a caption (class CActiveMessage): the widget list base and
 * an empty field after it. */
TitleCaption *ConstructTitleCaption(TitleCaption *caption)
{
    ConstructDisplayContainer(caption);
    caption->vtable = &gActiveMessageVtable;
    caption->unknownD8 = 0;
    return caption;
}

/* Moves a title sprite to (x, y). */
void MoveTitleSprite(SceneSprite *sprite, int x, int y)
{
    sprite->x = x;
    sprite->y = y;
}

/* Sets the brightness of `layers` on both screens: the colour effect "fade
 * to black or white" (2) with `level` from -16 (black) to 16 (white). */
void SetBothScreensBrightness(TitleScreen *title, int layers, int level)
{
    gMenuDisplayWindows.mainEffect[0] = 2;
    gMenuDisplayWindows.mainEffect[1] = layers;
    gMenuDisplayWindows.mainBrightness = level;
    gMenuDisplayWindows.subEffect[0] = 2;
    gMenuDisplayWindows.subEffect[1] = layers;
    gMenuDisplayWindows.subBrightness = level;
}
