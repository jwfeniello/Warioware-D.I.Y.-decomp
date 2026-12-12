/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeToPaintScreen ov017_021fc428_usa_point_update
#define SetAnimationCallback target_0200ee5c
#define ShowControlWithParams target_02012198
#define gNoCallback target_020bfc00_a902
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback target_02205524[]; /* the object screen's callback table */
void SetAnimationCallback();
void ShowControlWithParams();

#define CALLBACK_ENTER_PAINT_SCREEN 15 /* EnterGraphicsSceneMode */

/* Animation end callback of the name editor after a new animation was
 * named (table entry 35): clears the cost display's callback and starts
 * the screen fade with EnterGraphicsSceneMode at its end, which opens the
 * paint screen on the new animation. */
void FadeToPaintScreen(GraphicsObjectMenu *menu) {
    extern const GraphicsCallback gNoCallback; /* the empty callback */

    SetAnimationCallback(&menu->costList, 0, gNoCallback);
    ShowControlWithParams(menu->fadeControl, 2, 0x10, 1, 1);
    {
        GraphicsCallback callback;
        callback.function = target_02205524[CALLBACK_ENTER_PAINT_SCREEN].function;
        callback.thisAdjust = target_02205524[CALLBACK_ENTER_PAINT_SCREEN].thisAdjust - 0x70;
        menu->fadeCallback = callback;
    }
}
