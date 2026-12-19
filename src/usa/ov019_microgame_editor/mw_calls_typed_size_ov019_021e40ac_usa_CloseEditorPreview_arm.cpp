/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopTrialPlay ov019_021e40ac_usa_CloseEditorPreview
#define SetControlVisibility target_0200ea20
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define GetPaletteIndexForTarget target_02007eb0
#define gMicrogameEditorCallbacks target_0220b5e0
#define ResetEditorIdleTimer target_02039d3c
#define gPalettes target_021a0a6c
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define ToggleTrialPlay target_021e42c0
#define ShowPromptTextFromRecord target_02037d3c
#define RestartMicrogameRuntime target_01ff9d5c
#define PositionObjectSpriteOverlays target_02033068
#define UpdatePreviewTimeDisplay target_021e9c3c
#define StartMotionDelay target_0200f274
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The layout that gives the callback table its type: the scene's own
 * control (Parent) sits at 0x38 = 56, so casting a scene member function
 * to a member of the control adjusts `this` by 56. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
void SetControlVisibility(void *, int), ResetEditorIdleTimer(MicrogameEditor *);
}
/* A palette resource: `colors` points at its 16-bit colours. */
struct Palette {
  int id;
  unsigned short *colors;
  int other;
};
extern "C" {
extern Palette gPalettes[];
void ShowButtonStateAndPlaySound(MicrogameEditor *, void *, int, int, int),
    SetEntryAnimation(EditorControl *, int, int), ToggleTrialPlay(MicrogameEditor *, void *),
    ShowPromptTextFromRecord(MicrogameEditor *, void *, int), RestartMicrogameRuntime(MicrogameRuntime *),
    PositionObjectSpriteOverlays(EditorSprite *), UpdatePreviewTimeDisplay(MicrogameEditor *),
    StartMotionDelay(EditorPanel *, int), NNS_SndPlayerStopSeqByPlayerNo(int, int);
int GetPaletteIndexForTarget(int);
}

/* Stops the preview: when called from a button, animates it with a sound
 * and shows its prompt text; unless paused, resets the play button
 * (controls56C0[1]) and the playback controls. Then restarts the runtime,
 * re-places the object sprites of the stage display, clears colours 16-31
 * of palette resource GetPaletteIndexForTarget(20), hides firstTabPanel and
 * the result marker, updates the time display, starts a panel transition
 * on the scene control (animation 16, then callback 131), stops sound
 * players 11-15 and resets the idle timer. */
extern "C" void StopTrialPlay(MicrogameEditor *editor, void *button) {
  if (button)
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  if (!editor->runtime.paused) {
    SetEntryAnimation(&editor->controls56C0[1], 0, 0);
    ToggleTrialPlay(editor, 0);
  }
  if (button)
    ShowPromptTextFromRecord(editor, button, 0);
  RestartMicrogameRuntime(&editor->runtime);
  for (int i = 0; i < EDITOR_OBJECTS; ++i)
    PositionObjectSpriteOverlays(&editor->stageDisplay.sprites[i]);
  for (int i = 0; i < 16; ++i)
    gPalettes[GetPaletteIndexForTarget(20)].colors[i + 16] = 0;
  SetControlVisibility(&editor->firstTabPanel, 0);
  SetControlVisibility(&editor->controls6488[6], 0);
  UpdatePreviewTimeDisplay(editor);
  editor->control.flags |= CONTROL_BUSY;
  StartMotionDelay(&editor->control, 16);
  *(Callback *)&editor->control.onFinish = static_cast<Callback>(gMicrogameEditorCallbacks[131]);
  for (int i = 0; i < 4; ++i)
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 0);
  NNS_SndPlayerStopSeqByPlayerNo(15, 0);
  ResetEditorIdleTimer(editor);
}
