/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorListAndPanel ov019_02203a20_usa_m2c_objects_sweep_sp2p4_args
#define PositionEditorPanel_022041c0 target_022041c0
#define gNoCallback target_020bfc00
#define ShowRuleTextPage target_02203818
/* NAMES END */
typedef int s32;
#include "wwdiy/microgame_editor.h"

void PositionEditorPanel_022041c0();
extern EditorCallback gNoCallback;   /* the empty callback */
void ShowRuleTextPage();

/* Positions the list, then the panel with no finish callback. */
void PositionEditorListAndPanel(MicrogameEditor *editor) {
    ShowRuleTextPage(editor);
    PositionEditorPanel_022041c0(editor, gNoCallback);
}
