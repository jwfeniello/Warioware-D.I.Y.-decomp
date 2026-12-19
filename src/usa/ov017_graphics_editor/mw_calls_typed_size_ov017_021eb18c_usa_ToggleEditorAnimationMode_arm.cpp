/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleAnimationPlayback ov017_021eb18c_usa_ToggleEditorAnimationMode
#define AnimatePromptTextFromTable target_02037cf8
#define UpdatePlayButtonIcon target_021f388c
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtFrameCount target_02031458
#define PlaySoundEffect target_02005ba4
#define ShowButtonStateAndPlaySound target_02037bd4
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define DrawSelectionFrame target_021f2d0c
#define ShowEditedImageOnSubScreen target_021f311c
#define UpdateGraphicsMenuObjects target_021f3ae8
#define SetZoomLevelIcon target_021f3518
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtFrameCount(u8 *, int, int); /* frame count */
void AnimatePromptTextFromTable(GraphicsEditor *, GraphicsWidget *, int, int), PlaySoundEffect(GraphicsSound *, int),
    ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, int, int, int),
    ClampCanvasScrollAndUpdateArrows(GraphicsEditor *),
    DrawSelectionFrame(GraphicsEditor *), ShowEditedImageOnSubScreen(GraphicsEditor *), UpdatePlayButtonIcon(GraphicsEditor *, int),
    UpdateGraphicsMenuObjects(GraphicsEditor *, int), SetZoomLevelIcon(GraphicsEditor *),
    SetControlVisibility(GraphicsWidget *, int);
}

/* Press handler of what is probably the play button: refuses (prompt 2,
 * sound 3) for a one-frame animation. Otherwise toggles animationPlaying, animates the
 * button and shows the prompt for the new state, restarts the timer of
 * playerList, redraws the canvas view, frame and border, the play button icon
 * (UpdatePlayButtonIcon), the menu objects and the zoom icon, and hides
 * widgets10A58. */
extern "C" void ToggleAnimationPlayback(GraphicsEditor *editor,
                                                             GraphicsWidget *button) {
  if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject,
                      gGraphicsEditAnimation) <= 1) {
    AnimatePromptTextFromTable(editor, button, 2, 0);
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  editor->animationPlaying = !editor->animationPlaying;
  ShowButtonStateAndPlaySound(editor, button, !editor->animationPlaying, 1, 0);
  AnimatePromptTextFromTable(editor, button, editor->animationPlaying, 0);
  editor->playerList.timer = -32768;
  ClampCanvasScrollAndUpdateArrows(editor);
  DrawSelectionFrame(editor);
  ShowEditedImageOnSubScreen(editor);
  UpdatePlayButtonIcon(editor, 0);
  UpdateGraphicsMenuObjects(editor, 0);
  SetZoomLevelIcon(editor);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(&editor->widgets10A58[i], 0);
}
