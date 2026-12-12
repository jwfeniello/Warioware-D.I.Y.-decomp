/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorListAndPanel ov019_02203a20_usa_m2c_objects_sweep_sp2p4_args
#define PositionEditorPanel_022041c0 target_022041c0
#define PositionEditorList target_02203818
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

M2C_UNK PositionEditorPanel_022041c0();
extern EditorCallback target_020bfc00;   /* the empty callback */
void PositionEditorList();

/* Positions the list, then the panel with no finish callback. */
void PositionEditorListAndPanel(MicrogameEditor *editor) {
    PositionEditorList(editor);
    PositionEditorPanel_022041c0(editor, target_020bfc00);
}
