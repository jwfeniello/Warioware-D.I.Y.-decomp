/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTrackSelectionControls ov018_021ea1b8_usa_context
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 UpdateNoteSelectionHighlight_021eaf3c();

/* When a selection exists: marks an edit as pending, clears bit 0
 * of motionFlags of selection panel button widgets314C[10] and sets it on
 * [11] and [12], then updates the selection highlight. */
void ShowTrackSelectionControls(NoteEditor *editor) {
    if (editor->selectTrack == -1) {
        return;
    }
    editor->editPending = 1;
    editor->widgets314C[10].motionFlags = (u8) (editor->widgets314C[10].motionFlags & ~1);
    editor->widgets314C[11].motionFlags = (u8) ((editor->widgets314C[11].motionFlags & ~1) | 1);
    editor->widgets314C[12].motionFlags = (u8) ((editor->widgets314C[12].motionFlags & ~1) | 1);
    UpdateNoteSelectionHighlight_021eaf3c(editor);
}
