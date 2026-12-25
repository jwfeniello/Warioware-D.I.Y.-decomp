typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtFrameCount(u8 *, int, int); /* frame count */
void ShowTimedButtonHint(GraphicsEditor *, GraphicsWidget *, int, int),
    ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, int, int, int),
    ClampCanvasScrollAndUpdateArrows(GraphicsEditor *),
    DrawSelectionFrame(GraphicsEditor *),
    ShowEditedImageOnSubScreen(GraphicsEditor *),
    UpdatePlayButtonIcon(GraphicsEditor *, int),
    UpdateGraphicsMenuObjects(GraphicsEditor *, int),
    SetZoomLevelIcon(GraphicsEditor *);
}

/* Press handler of what is probably the play button: refuses (prompt 2,
 * sound 3) for a one-frame animation. Otherwise toggles animationPlaying, animates the
 * button and shows the prompt for the new state, restarts the timer of
 * playerList, redraws the canvas view, frame and border, the play button icon
 * (UpdatePlayButtonIcon), the menu objects and the zoom icon, and hides
 * playerNumbers. */
extern "C" void ToggleAnimationPlayback(GraphicsEditor *editor,
                                                             GraphicsWidget *button) {
  if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject,
                      gGraphicsEditAnimation) <= 1) {
    ShowTimedButtonHint(editor, button, 2, 0);
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  editor->animationPlaying = !editor->animationPlaying;
  ShowButtonStateAndPlaySound(editor, button, !editor->animationPlaying, 1, 0);
  ShowTimedButtonHint(editor, button, editor->animationPlaying, 0);
  editor->playerList.timer = -32768;
  ClampCanvasScrollAndUpdateArrows(editor);
  DrawSelectionFrame(editor);
  ShowEditedImageOnSubScreen(editor);
  UpdatePlayButtonIcon(editor, 0);
  UpdateGraphicsMenuObjects(editor, 0);
  SetZoomLevelIcon(editor);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(&editor->playerNumbers[i], 0);
}
