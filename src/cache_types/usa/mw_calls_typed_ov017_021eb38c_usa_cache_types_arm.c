/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleFrameOverlayButton ov017_021eb38c_usa_cache_types
#define AnimatePromptTextFromTable target_02037cf8
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtFrameCount target_02031458
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define ToggleBackgroundLayerButton target_021eb2c0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditAnimation; /* animation being edited */
s32 GetObjectArtFrameCount(u8 *, s32, s32); /* frame count */
void PlaySoundEffect(GraphicsSound *, s32);
void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, int, s32, s32);
void AnimatePromptTextFromTable(GraphicsEditor *, GraphicsWidget *, s32, s32);
void ToggleBackgroundLayerButton(GraphicsEditor *, GraphicsWidget *);

/* Press handler of the onion skin button (frameWidgets[11]): refuses
 * (sound 3, prompt 2) for a one-frame animation. Turning the onion skin on
 * first turns the background off (through its button). Toggles
 * onionSkinShown, animates the button and shows the prompt for the new
 * state. */
void ToggleFrameOverlayButton(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 shown;
    s32 off;

    if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) == 1) {
        PlaySoundEffect(&editor->soundEffects, 3);
        AnimatePromptTextFromTable(editor, button, 2, 0);
        return;
    }
    if ((editor->backgroundShown != 0) && (editor->onionSkinShown == 0)) {
        ToggleBackgroundLayerButton(editor, &editor->frameWidgets[FRAME_BACKGROUND_BUTTON]);
    }
    if (editor->onionSkinShown == 0) {
        shown = 1;
    } else {
        shown = 0;
    }
    editor->onionSkinShown = shown;
    if (editor->onionSkinShown == 0) {
        off = 1;
    } else {
        off = 0;
    }
    ActivateButtonAndPlaySound(editor, button, off, 1, 0);
    AnimatePromptTextFromTable(editor, button, (s32) editor->onionSkinShown, 0);
}
