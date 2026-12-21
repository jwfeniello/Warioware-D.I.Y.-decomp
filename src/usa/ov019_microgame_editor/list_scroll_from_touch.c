typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

typedef struct TouchPoint {
    u16 x;
    u16 y;
} TouchPoint;

extern u8 gTouchInput[];
extern TouchPoint *GetTouchPosition();
extern s32 GetEditorMaxScroll();
/* The division helper is called by name: the names block maps it to its
 * retail address, which a plain `/` would not use. */
extern s32 _s32_div_f();

/* While the scroll bar `bar` is held and the list can scroll, sets the
 * scroll target from the stylus y: the scroll at the start of the drag plus
 * the largest scroll times the stylus offset from the bar top, divided by
 * the length of the bar's travel. SetEditorListScrollFromTouchB is the same
 * code. */
void SetEditorListScrollFromTouchA(MicrogameEditor *editor, EditorControl *bar) {
    s16 top;
    s16 offset;
    s32 maxScroll;
    s32 canScroll;

    if (((u32) (bar->touchState << 25) >> 31) == 0) {  /* CONTROL_HELD, read as a bit field */
        return;
    }
    if (GetEditorMaxScroll(editor) >= 1) {
        canScroll = 1;
    } else {
        canScroll = 0;
    }
    if (canScroll == 0) {
        return;
    }
    maxScroll = GetEditorMaxScroll(editor);
    offset = bar->top56;
    top = bar->top52;
    editor->listScrollTarget = (s32) (editor->scrollDragStart + _s32_div_f(maxScroll * (GetTouchPosition(gTouchInput)->y - (top + offset)), editor->scrollTrackLength));
}

/* The same code as SetEditorListScrollFromTouchA. */
void SetEditorListScrollFromTouchB(MicrogameEditor *editor, EditorControl *bar) {
    s16 top;
    s16 offset;
    s32 maxScroll;
    s32 canScroll;

    if (((u32) (bar->touchState << 25) >> 31) == 0) {  /* CONTROL_HELD, read as a bit field */
        return;
    }
    if (GetEditorMaxScroll(editor) >= 1) {
        canScroll = 1;
    } else {
        canScroll = 0;
    }
    if (canScroll == 0) {
        return;
    }
    maxScroll = GetEditorMaxScroll(editor);
    offset = bar->top56;
    top = bar->top52;
    editor->listScrollTarget = (s32) (editor->scrollDragStart + _s32_div_f(maxScroll * (GetTouchPosition(gTouchInput)->y - (top + offset)), editor->scrollTrackLength));
}
