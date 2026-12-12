/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorPlaybackSpeed ov019_021e922c_usa_SetEditorPlaybackSpeed
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
#define ClampInt_021e93b8 target_021e93b8
#define AnimatePromptTextFromTable target_02037cf8
#define PlaySoundEffect target_02005ba4
#define SetEditorPlaybackSpeedWidget target_021e9a38
#define SetPlaybackSpeedFields target_021e45fc
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* EditorControl.touchState as bit fields: bit 6 is CONTROL_HELD. */
struct TouchFlags {
  unsigned char unused : 6, held : 1, rest : 1;
};
/* The preview display (Display in wwdiy/microgame.h, which leaves slot 7
 * unnamed): slot 7 takes the preview speed. */
class PreviewDisplay {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void setSpeed(int);
};
extern "C" {
extern u8 gTouchInput[];   /* touch input state */
extern u8 target_0220cd30[];   /* probably the editor's control layout; +0xC2 is the x of the speed slider */
extern int target_022089c4[];  /* preview speed per playbackSpeed */
unsigned short *GetTouchHistoryEntry(u8 *, int);
void ClampInt_021e93b8(int *, int, int), AnimatePromptTextFromTable(MicrogameEditor *, EditorControl *, int, int),
    PlaySoundEffect(void *, int), SetEditorPlaybackSpeedWidget(MicrogameEditor *, int),
    SetEntryAnimation(EditorControl *, int, int), SetPlaybackSpeedFields(MicrogameRuntime *, int),
    ResetEditorIdleTimer(MicrogameEditor *);
}

#define SPEED_SLIDER_X (*(short *)(target_0220cd30 + 194))
#define SPEED_STEP_PIXELS 12
#define PLAYBACK_SPEEDS 3
/* The three speed marks are controls56C0[4]-[6]. */
#define FIRST_SPEED_MARK 4

/* Drag handler of the playback speed slider: while it is held, sets
 * playbackSpeed (0-2) from the touch x relative to the slider; when it
 * changes, animates the prompt text and plays sound 216 (faster) or 215
 * (slower). Moves the slider knob, highlights the matching speed mark,
 * passes the speed from data_022089c4 to the runtime and the preview
 * display, sets the animation of controls6488[3] to 2 x speed (clearing
 * its imageF4 while paused) and resets the idle timer. */
extern "C" void SetEditorPlaybackSpeed(MicrogameEditor *editor,
                                       EditorControl *slider) {
  if (!((TouchFlags *)&slider->touchState)->held)
    return;
  unsigned short *touch = GetTouchHistoryEntry(gTouchInput, slider->touchIndex);
  int previous = editor->playbackSpeed;
  editor->playbackSpeed = (*touch - SPEED_SLIDER_X) / SPEED_STEP_PIXELS + 1;
  ClampInt_021e93b8(&editor->playbackSpeed, 0, PLAYBACK_SPEEDS - 1);
  if (editor->playbackSpeed != previous) {
    AnimatePromptTextFromTable(editor, slider, editor->playbackSpeed, 0);
    PlaySoundEffect(editor->soundEffects,
                    editor->playbackSpeed > previous ? 216 : 215);
  }
  SetEditorPlaybackSpeedWidget(editor, 1);
  for (int i = FIRST_SPEED_MARK; i <= FIRST_SPEED_MARK + 2; i++)
    SetEntryAnimation(&editor->controls56C0[i], 0,
                      i - FIRST_SPEED_MARK == editor->playbackSpeed);
  SetPlaybackSpeedFields(&editor->runtime, target_022089c4[editor->playbackSpeed]);
  ((PreviewDisplay *)&editor->stageDisplay)
      ->setSpeed(target_022089c4[editor->playbackSpeed]);
  SetEntryAnimation(&editor->controls6488[3], 0, editor->playbackSpeed * 2);
  if (editor->runtime.paused)
    editor->controls6488[3].imageF4 = 0;
  ResetEditorIdleTimer(editor);
}
