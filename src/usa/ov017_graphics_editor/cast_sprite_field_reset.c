typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#define NULL 0

void SetEntryAnimation();
extern u8 gTypeInfoCSprite[];
void * __dynamic_cast();

/* Probably the release callbacks of the four canvas scroll buttons: each
 * follows one StartCanvasScroll* press handler in the binary, stops
 * scrolling on that handler's axis and sets the button, cast to a sprite
 * entry, back to animation 0. */

/* After StartCanvasScrollYNegative. */
void StopCanvasScrollYNegative(GraphicsEditor *editor, void *button) {
    void *entry;

    entry = button;
    editor->scrollDirY = 0;
    if (entry != NULL) {
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (entry == NULL) {
        return;
    }
    SetEntryAnimation(entry, 0, 0);
}

/* After StartCanvasScrollYPositive. */
void StopCanvasScrollYPositive(GraphicsEditor *editor, void *button) {
    void *entry;

    entry = button;
    editor->scrollDirY = 0;
    if (entry != NULL) {
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (entry == NULL) {
        return;
    }
    SetEntryAnimation(entry, 0, 0);
}

/* After StartCanvasScrollXNegative. */
void StopCanvasScrollXNegative(GraphicsEditor *editor, void *button) {
    void *entry;

    entry = button;
    editor->scrollDirX = 0;
    if (entry != NULL) {
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (entry == NULL) {
        return;
    }
    SetEntryAnimation(entry, 0, 0);
}

/* After StartCanvasScrollXPositive. */
void StopCanvasScrollXPositive(GraphicsEditor *editor, void *button) {
    void *entry;

    entry = button;
    editor->scrollDirX = 0;
    if (entry != NULL) {
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (entry == NULL) {
        return;
    }
    SetEntryAnimation(entry, 0, 0);
}
