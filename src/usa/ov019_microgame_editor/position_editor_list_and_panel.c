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
