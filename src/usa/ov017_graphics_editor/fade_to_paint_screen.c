typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_display.h"

extern GraphicsCallback gObjectMenuCallbacks[]; /* the object screen's callback table */
void PlayMotionWithCallback();

#define CALLBACK_ENTER_PAINT_SCREEN 15 /* EnterGraphicsSceneMode */

/* Animation end callback of the name editor after a new animation was
 * named (table entry 35): clears the cost display's callback and starts
 * the screen fade with EnterGraphicsSceneMode at its end, which opens the
 * paint screen on the new animation. */
void FadeToPaintScreen(GraphicsObjectMenu *menu) {
    extern const GraphicsCallback gNoCallback; /* the empty callback */

    PlayMotionWithCallback(&menu->costList, 0, gNoCallback);
    StartDisplayFade(menu->fadeControl, 2, 0x10, 1, 1);
    {
        GraphicsCallback callback;
        callback.function = gObjectMenuCallbacks[CALLBACK_ENTER_PAINT_SCREEN].function;
        callback.thisAdjust = gObjectMenuCallbacks[CALLBACK_ENTER_PAINT_SCREEN].thisAdjust - 0x70;
        menu->fadeCallback = callback;
    }
}
