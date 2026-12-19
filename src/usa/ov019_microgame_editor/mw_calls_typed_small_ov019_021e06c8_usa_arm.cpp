/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_021e06c8 ov019_021e06c8_usa_call
#define HideMicrogameEditorHelp ov019_021e0760_usa_call
#define ShowMicrogameEditorHelp ov019_021e077c_usa_body
#define ClampRuleValue ov019_021e389c_usa_call
#define SetTrialPlayTempo ov019_021e45fc_usa
#define DeselectEditorObject ov019_021e8404_usa_call
#define SelectArtPlaybackStyle ov019_021e8c84_usa_call
#define SelectArtPlaybackSpeed ov019_021e8d08_usa_call
#define BeginEditorStartSetup ov019_021e983c_usa_call
#define DeclineEditorStartSetup ov019_021e98ac_usa_call
#define ClampS16_021eb858 ov019_021eb858_usa_call
#define EndAnimationFrameChange ov019_021effe8_usa_call
#define SwapEditorCoordinates ov019_021f0844_usa_body
#define GetTouchYInEditorControl ov019_021f0b50_usa_call
#define GrabEditorScrollBar ov019_021f0b78_usa_call
#define GetEditorMaxScroll ov019_021f0d64_usa_body
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
#define RefreshEditorObjectToolbar target_021fd5b0
#define IsRuleItemLocked target_02206510
#define MoveDisplayObjectToObject target_0200f144
#define RefreshEditorFrameButtons target_022042d4
#define JumpObjectMotionToMiddle target_0200e460
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define ReturnMessageBar target_02039864
#define PlaySoundIfEnabled target_02005b84
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshArtSpeedButtons target_021fb548
#define SetEditorBgMode1 target_022043bc
#define LoadRuleCornerIcon target_021f7370
#define LoadEditorPanelTiles3480 target_021f7684
#define AdvanceStepSequence target_02001c50
#define OpenEditorArtChoice target_0220044c
#define ShowEditorModeButtons target_02203680
#define RefreshAnimationFrameControls target_021f9654
#define SetControlVisibility target_0200ea20
#define GetTouchHistoryEntry target_02005950
/* NAMES END */
#include "wwdiy/microgame_editor.h"
#include "wwdiy/menu_ui.h"

extern "C" {
extern unsigned char gTouchInput[];
void ReturnMessageBar(MicrogameEditor *editor);
void PlaySoundEffect(void *, int);
void PlaySoundIfEnabled(void *, int);
int IsSaveFlag2ClearOrEditLocked(void);
void RefreshEditorObjectToolbar(MicrogameEditor *editor, int, int, int);
void ResetEditorIdleTimer(MicrogameEditor *editor);
int IsRuleItemLocked(MicrogameEditor *editor, int object, int rule, int item);
void MoveDisplayObjectToObject(void *, void *, int, int);
void RefreshEditorFrameButtons(MicrogameEditor *editor, int);
void LoadEditorOptionTilemap_021f80f8(MicrogameEditor *editor);
void RefreshArtSpeedButtons(MicrogameEditor *editor);
void SetEditorBgMode1(MicrogameEditor *editor);
void LoadRuleCornerIcon(MicrogameEditor *editor);
void LoadEditorPanelTiles3480(MicrogameEditor *editor);
void AdvanceStepSequence(EditorStateMachine *state, int);
void OpenEditorArtChoice(MicrogameEditor *editor, int);
void ShowEditorModeButtons(MicrogameEditor *editor);
void JumpObjectMotionToMiddle(EditorControl *);
void RefreshAnimationFrameControls(MicrogameEditor *editor);
void SetControlVisibility(void *, int);
unsigned short *GetTouchHistoryEntry(void *touch, int index);
void SetEntryAnimation(EditorControl *, int, int);
int target_021f0d64(MicrogameEditor *editor);
}

#define SOUND_CANCEL 6
#define SOUND_SELECT 14
#define SOUND_SCROLL_GRAB 207
#define MUSIC_SETUP 0x169           /* on sound29E8 */
#define PLAYBACK_CURSOR 8           /* artPlaybackButtons[8] marks the style, [9] the speed */
#define SPEED_CURSOR 9
#define FIRST_SPEED_BUTTON 3
#define FRAME_CHANGE_MARKER 5       /* controlsFF00 */

/* Scene virtual slot 12; this scene needs nothing done there. */
extern "C" void DoNothing_021e06c8(void) {
}

/* Scene virtual slots 16 and 17, a pair: the first sends the message bar
 * back and stops timed messages, the second allows them again. Probably
 * called around a lesson's script, as in the music editor. */
extern "C" void HideMicrogameEditorHelp(MicrogameEditor *editor) {
  ReturnMessageBar(editor);
  ((SceneBase *)editor)->barTextAllowed = 0;
}

extern "C" void ShowMicrogameEditorHelp(MicrogameEditor *editor) {
  ((SceneBase *)editor)->barTextAllowed = 1;
}

/* Keeps a value read from the game data within what the editor can show. */
extern "C" unsigned ClampRuleValue(unsigned value, unsigned low, unsigned high) {
  if (value < low)
    value = low;
  if (value > high)
    return high;
  return value;
}

/* Sets the speed the previewed game runs at. */
extern "C" void SetTrialPlayTempo(volatile MicrogameRuntime *runtime, int speed) {
  runtime->tempo = speed;
  *(volatile int *)runtime->reserved10 = speed;
}

/* Object view: drops the chosen object, with the cancel sound if there was
 * one. */
extern "C" void DeselectEditorObject(MicrogameEditor *editor) {
  if (editor->chosenObject != -1)
    PlaySoundEffect(editor->soundEffects, SOUND_CANCEL);
  editor->chosenObject = -1;
  RefreshEditorObjectToolbar(editor, 0, 0, 0);
  ResetEditorIdleTimer(editor);
}

/* "Animation style and speed?": press handler of the three animation
 * styles. A locked rule item cannot be changed. */
extern "C" void SelectArtPlaybackStyle(MicrogameEditor *editor, EditorControl *button) {
  if (IsRuleItemLocked(editor, editor->object, editor->rule, editor->item) == 0) {
    editor->option = button->id;
    MoveDisplayObjectToObject(&editor->artPlaybackButtons[PLAYBACK_CURSOR], button, 8, 4);
    RefreshEditorFrameButtons(editor, 0);
    LoadEditorOptionTilemap_021f80f8(editor);
    RefreshArtSpeedButtons(editor);
    PlaySoundEffect(editor->soundEffects, SOUND_SELECT);
    ResetEditorIdleTimer(editor);
  }
}

/* The same for the five animation speeds. */
extern "C" void SelectArtPlaybackSpeed(MicrogameEditor *editor, EditorControl *button) {
  if (IsRuleItemLocked(editor, editor->object, editor->rule, editor->item) == 0) {
    editor->artSpeed = button->id - FIRST_SPEED_BUTTON;
    MoveDisplayObjectToObject(&editor->artPlaybackButtons[SPEED_CURSOR], button, 8, 4);
    RefreshEditorFrameButtons(editor, 0);
    PlaySoundEffect(editor->soundEffects, SOUND_SELECT);
    ResetEditorIdleTimer(editor);
  }
}

/* Yes to "First, decide what this object will do at the beginning of the
 * game (Start). Ready?": opens the first question, "Set to which art?",
 * and starts the setup music if the music is on. */
extern "C" void BeginEditorStartSetup(MicrogameEditor *editor) {
  SetEditorBgMode1(editor);
  LoadRuleCornerIcon(editor);
  LoadEditorPanelTiles3480(editor);
  editor->state.next = EDITOR_START_ART;
  AdvanceStepSequence(&editor->state, 0);
  OpenEditorArtChoice(editor, 0);
  ShowEditorModeButtons(editor);
  if (IsSaveFlag2ClearOrEditLocked())
    PlaySoundIfEnabled(editor->sound29E8, MUSIC_SETUP);
}

/* No to that prompt: stays in the object view and puts its Add and Cancel
 * buttons back. */
extern "C" void DeclineEditorStartSetup(MicrogameEditor *editor) {
  RefreshEditorObjectToolbar(editor, 0, 0, 0);
  JumpObjectMotionToMiddle(&editor->controls2AC8[TOOLBAR_ADD]);
  JumpObjectMotionToMiddle(&editor->controls2AC8[TOOLBAR_CANCEL]);
}

/* Keeps a coordinate within low and high. */
extern "C" void ClampS16_021eb858(short *value, int low, int high) {
  if (*value < low)
    *value = low;
  if (*value > high)
    *value = high;
}

/* Redraws the frame buttons of the chosen art and hides the marker that a
 * frame change shows. */
extern "C" void EndAnimationFrameChange(MicrogameEditor *editor) {
  RefreshAnimationFrameControls(editor);
  SetControlVisibility(&editor->controlsFF00[FRAME_CHANGE_MARKER], 0);
}

/* Swaps two coordinates, for an area drawn from right to left or from the
 * bottom up. */
extern "C" void SwapEditorCoordinates(short *a, short *b) {
  short first = *a;
  *a = *b;
  *b = first;
}

/* The touch's y inside a control (an EditorControl, seen as the shared
 * sprite class), for entry `touch` of the touch
 * history. */
extern "C" int GetTouchYInEditorControl(MenuSprite *control, int touch) {
  short top = control->screenY;
  return (short)(GetTouchHistoryEntry(gTouchInput, touch)[1] - top);
}

/* The scroll bar of a list is touched: if the list can scroll at all,
 * remembers where it was, lights the bar's two ends and plays the grab
 * sound. */
extern "C" void GrabEditorScrollBar(MicrogameEditor *editor) {
  /* GetEditorMaxScroll below, called by its link name. */
  int canScroll = target_021f0d64(editor) >= 1;
  if (canScroll) {
    editor->scrollDragStart = editor->listScroll;
    SetEntryAnimation(&editor->listControlsB[9], 0, 1);
    SetEntryAnimation(&editor->listControlsB[15], 0, 1);
    PlaySoundEffect(editor->soundEffects, SOUND_SCROLL_GRAB);
  }
}

/* The furthest the list can scroll, in rows; 0 or less when all of it
 * fits. */
extern "C" int GetEditorMaxScroll(MicrogameEditor *editor) {
  return editor->listRows - (editor->listRowOffset + editor->listVisibleRows);
}
