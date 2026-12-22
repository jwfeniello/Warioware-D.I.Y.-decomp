typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"
#define NULL 0

extern GraphicsCallback gNoCallback; /* the empty callback */
void MoveLeftThen(GraphicsWidget *, s32, u32, void *, GraphicsCallback);

/* Vtable slot 16: slides modeIcon off the screen, 72 pixels to the left of its
 * place at x 32, without an end callback, and sets overlayShown (slot 17 brings
 * it back and clears it). */
void ShowEditorOverlayControl(GraphicsObjectMenu *menu) {
    void *receiver;

    receiver = menu;
    if (menu != NULL) {
        receiver = &menu->vtable38;
    }
    MoveLeftThen(&menu->modeIcon, 0x48, 8U, receiver, gNoCallback);
    SetMotionReverse(&menu->modeIcon, 0);
    menu->overlayShown = 1;
}
