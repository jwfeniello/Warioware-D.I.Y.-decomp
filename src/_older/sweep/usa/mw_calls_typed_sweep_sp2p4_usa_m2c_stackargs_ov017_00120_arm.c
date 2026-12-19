/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetAnimationForEditorMode ov017_021eef00_usa_m2c_stackargs_sweep_sp2p4_natural
#define SetEntryAnimation target_02011960
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for __dynamic_cast */
extern s32 gTypeInfoCSprite;
void *__dynamic_cast(void *, s32 *, s32 *, s32);
void SetEntryAnimation(void *, s32, s32);

/* Callback for a widget: activates it and, cast to a sprite entry, sets
 * its animation by the current tool: 1 for the stamp tool, 2 for the text
 * tool, 0 otherwise. */
void SetWidgetAnimationForEditorMode(GraphicsEditor *editor, GraphicsWidget *widget) {
    void *entry;

    entry = widget;
    GRAPHICS_SET_ACTIVE(entry, 1);
    if (entry != NULL) {
        entry = __dynamic_cast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry == NULL) {
        return;
    }
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        SetEntryAnimation(entry, 0, 1);
        return;
    case GRAPHICS_TOOL_TEXT:
        SetEntryAnimation(entry, 0, 2);
        return;
    default:
        SetEntryAnimation(entry, 0, 0);
        return;
    }
}
