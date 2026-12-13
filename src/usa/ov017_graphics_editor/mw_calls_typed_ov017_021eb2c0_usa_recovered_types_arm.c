/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleBackgroundLayerButton ov017_021eb2c0_usa_recovered_types
#define DrawSelectionFrame target_021f2d0c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ToggleFrameOverlayButton target_021eb38c
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define CopyBackgroundUnderObject target_021f2b74
#define UpdateGraphicsMenuObjects target_021f3ae8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void DrawSelectionFrame(GraphicsEditor *);
void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, s32, s32, s32);
void AnimatePromptTextFromTable(GraphicsEditor *, GraphicsWidget *, s32, s32);
void ToggleFrameOverlayButton(GraphicsEditor *, GraphicsWidget *);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *);
void CopyBackgroundUnderObject(GraphicsEditor *);
void target_021f311c(GraphicsEditor *); /* DrawGraphicsCanvasBorder */
void UpdateGraphicsMenuObjects(GraphicsEditor *, s32);

/* Press handler of the background button (frameWidgets[10]): turning the
 * background on first turns the onion skin off (through its button).
 * Toggles backgroundShown, draws the background tiles when it is now on,
 * animates the button and shows the prompt for the new state, then
 * redraws the canvas view, frame, border and the menu objects. */
void ToggleBackgroundLayerButton(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 shown;
    s32 off;

    if ((editor->backgroundShown == 0) && (editor->onionSkinShown != 0)) {
        ToggleFrameOverlayButton(editor, &editor->frameWidgets[FRAME_ONION_SKIN_BUTTON]);
    }
    if (editor->backgroundShown == 0) {
        shown = 1;
    } else {
        shown = 0;
    }
    editor->backgroundShown = shown;
    if (editor->backgroundShown) {
        CopyBackgroundUnderObject(editor);
    }
    if (editor->backgroundShown == 0) {
        off = 1;
    } else {
        off = 0;
    }
    ActivateButtonAndPlaySound(editor, button, off, 1, 0);
    AnimatePromptTextFromTable(editor, button, (s32) editor->backgroundShown, 0);
    ClampCanvasScrollAndUpdateArrows(editor);
    DrawSelectionFrame(editor);
    target_021f311c(editor);
    UpdateGraphicsMenuObjects(editor, 0);
}
