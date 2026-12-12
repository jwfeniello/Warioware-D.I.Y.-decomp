/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorControlAnimAndPosition ov017_021ee18c_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef int s32;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

/* Entry 117 of the callback table: OpenEditorObjectGridPanel_021ebf90. */
#define CALLBACK_OPEN_OBJECT_GRID 117

extern GraphicsCallback target_02202600[]; /* the callback table */
void ShowControlWithParams(void *, s32, s32, s32, s8);

/* Starts the grid control animation with OpenEditorObjectGridPanel_021ebf90
 * (which opens the frame picker through OpenEditorGridPanel) as its end
 * callback. Entry 45 of the callback table, the first action of the prompt
 * of ConfigureSelectionPrompt_021eae30. */
void InitEditorControlAnimAndPosition(GraphicsEditor *editor) {
    ShowControlWithParams(editor->gridControl, 2, 0x10, 0x10, 1);
    {
        GraphicsCallback callback = target_02202600[CALLBACK_OPEN_OBJECT_GRID];
        callback.thisAdjust -= 0x70;
        editor->gridControlCallback = callback;
    }
}
