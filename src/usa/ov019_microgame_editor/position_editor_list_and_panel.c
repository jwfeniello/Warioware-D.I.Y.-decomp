typedef int s32;
#include "wwdiy/microgame_editor.h"

void SlidePreviewPanelBelowList();
extern EditorCallback gNoCallback;   /* the empty callback */
void ShowRuleTextPage();

/* Positions the list, then the panel with no finish callback. */
void PositionEditorListAndPanel(MicrogameEditor *editor) {
    ShowRuleTextPage(editor);
    SlidePreviewPanelBelowList(editor, gNoCallback);
}
