typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

void SetEntryAnimation();
extern u8 gTypeInfoCDisplayObject[]; /* RTTI descriptors for __dynamic_cast */
extern u8 gTypeInfoCSprite[];
void * __dynamic_cast();

/* Probably the release callbacks of the four canvas scroll buttons: each
 * follows one StartCanvasScroll* press handler in the binary, stops
 * scrolling on that handler's axis and sets the button, cast to a sprite
 * entry, back to animation 0. */

/* After StartCanvasScrollYNegative. */
void ClearFieldAndResetCastSprite_021ea254(GraphicsEditor *editor, void *button) {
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
void ClearFieldAndResetCastSprite_021ea334(GraphicsEditor *editor, void *button) {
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
void ClearFieldAndResetCastSprite_021ea418(GraphicsEditor *editor, void *button) {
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
void ClearFieldAndResetCastSprite_021ea4f8(GraphicsEditor *editor, void *button) {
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
