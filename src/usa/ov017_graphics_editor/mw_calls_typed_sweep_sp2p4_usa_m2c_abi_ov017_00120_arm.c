/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetAnimationForEditorMode ov017_021eef00_usa_m2c_abi_sweep_sp2p4_natural
#define SetEntryAnimation target_02011960
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

void SetEntryAnimation();
extern u8 gTypeInfoCDisplayObject[]; /* RTTI descriptors for DynamicCast */
extern u8 target_020c0588[];
void * DynamicCast();

/* Widget callback: sets the widget's active bit and, cast to a sprite
 * entry, gives it animation 1 for the stamp tool, 2 for the text tool and 0
 * for the others. */
void SetWidgetAnimationForEditorMode(GraphicsEditor *editor, GraphicsWidget *widget) {
    void *entry;

    entry = widget;
    widget->active = 1;
    if (entry != NULL) {
        entry = DynamicCast(entry, gTypeInfoCDisplayObject, target_020c0588, -1);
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
