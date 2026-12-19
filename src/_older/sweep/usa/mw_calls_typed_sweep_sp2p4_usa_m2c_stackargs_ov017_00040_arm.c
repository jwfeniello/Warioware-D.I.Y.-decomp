/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFieldAndResetCastSprite_021ea254 ov017_021ea254_usa_m2c_stackargs_sweep_sp2p4_natural
#define ClearFieldAndResetCastSprite_021ea334 ov017_021ea334_usa_m2c_stackargs_sweep_sp2p4_natural
#define ClearFieldAndResetCastSprite_021ea418 ov017_021ea418_usa_m2c_stackargs_sweep_sp2p4_natural
#define ClearFieldAndResetCastSprite_021ea4f8 ov017_021ea4f8_usa_m2c_stackargs_sweep_sp2p4_natural
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for __dynamic_cast */
extern s32 gTypeInfoCSprite;
void *__dynamic_cast(void *, s32 *, s32 *, s32);
void SetEntryAnimation(void *, s32, s32);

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
        entry = __dynamic_cast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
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
        entry = __dynamic_cast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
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
        entry = __dynamic_cast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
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
        entry = __dynamic_cast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry == NULL) {
        return;
    }
    SetEntryAnimation(entry, 0, 0);
}
