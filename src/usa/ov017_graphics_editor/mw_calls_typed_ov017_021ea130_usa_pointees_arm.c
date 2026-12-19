/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleGuideButton ov017_021ea130_usa_pointees
#define ShowButtonStateAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);
void AnimatePromptTextFromTable(GraphicsEditor *, GraphicsWidget *, s32, s32);

/* Press handler of the canvas overlay button (probably a grid): toggles
 * guideShown, animates the button (last argument -1 when it is now
 * on), shows the prompt for the new state and sets canvasChanged. */
void ToggleGuideButton(GraphicsEditor *editor, GraphicsWidget *button) {
    unsigned int on;

    /* Stored through a local: storing 1 or 0 in each branch compiles
     * differently. */
    if (editor->guideShown == 0) {
        on = 1;
    } else {
        on = 0;
    }
    editor->guideShown = on;
    if (editor->guideShown) {
        ShowButtonStateAndPlaySound(editor, button, 0, 1, -1);
    } else {
        ShowButtonStateAndPlaySound(editor, button, 1, 1, 0);
    }
    AnimatePromptTextFromTable(editor, button, (s32) editor->guideShown, 0);
    editor->canvasChanged = 1;
}
