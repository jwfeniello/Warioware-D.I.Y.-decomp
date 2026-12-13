/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorPlaybackControls ov019_021e42c0_usa_RefreshEditorPlaybackControls
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define PauseMicrogame target_01ff9e08
#define ResumeMicrogame target_01ff9e28
#define CountActiveMicrogameObjects target_020313b4
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowPromptTextFromRecord target_02037d3c
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define gSaveManagerHigh target_021cad24
#define ResetEditorIdleTimer target_02039d3c
#define gSaveWriteRecord target_021cb850
#define SetPlaybackSpeedFields target_021e45fc
#define SelectFirstEditorTab target_021e8274
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned u32;
#include "wwdiy/microgame_editor.h"
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(u8 **)((u8 *)&gSaveManagerHigh + 0xB2C))
extern "C" {
extern u32 target_022089c4[];   /* preview speeds, indexed by playbackSpeed */
/* PauseMicrogame sets runtime.paused and ResumeMicrogame clears
 * it: the two names look swapped (docs/microgame_engine.md). */
int PauseMicrogame(MicrogameRuntime *);
int ResumeMicrogame(MicrogameRuntime *);
int SetControlVisibility(void *, int);
int SetAnimationActive(void *, int);
int CountActiveMicrogameObjects(int);
int ActivateButtonAndPlaySound(MicrogameEditor *, void *, int, int, int);
int ShowPromptTextFromRecord(MicrogameEditor *, void *, int);
int ResetEditorIdleTimer(MicrogameEditor *);
int NNS_SndPlayerStopSeqByPlayerNo(int, int);
extern int target_020c94f4;   /* background layer settings */
extern int gSaveManagerHigh;
extern int gSaveWriteRecord;   /* CurrentGame */
int SetPlaybackSpeedFields(MicrogameRuntime *, int);
int SelectFirstEditorTab(MicrogameEditor *, int);
int SetEditorInputMode1(MicrogameEditor *);
}

/* Game words at 0xEA6C (see UpdateMicrogameEditorFrame); the halfword at
 * +0xE counts preview plays, up to 800. */
#define GAME_EDIT_TIME 0xEA6C
#define MAX_PLAYS 800

/* The play/pause button. When the preview is paused it starts playing:
 * selects the first tab, animates the button and shows its prompt (0
 * before the first play, 2 after), applies the playback speed, resumes
 * the runtime, sets controls6488[3].imageF4, deactivates toolbar controls
 * 4, 5, 0, 1 and 23-25, marks widget7CA0 busy, hides toolbar controls 26
 * and 27, shows controls56C0[8] and counts a play in the game. Otherwise
 * it pauses: animates the button (when there is one) with prompt 1,
 * pauses the runtime, activates toolbar controls 4 (with at least one
 * object), 5 (with at least two), 0, 1 and 23-25, shows 26 and 27, hides
 * controls56C0[8] and stops sound players 11-15. In both cases it then
 * resets the input mode and two scroll words of the background settings,
 * and shows each controls7ED8[i] while paused or when controls9468[i] is
 * visible. */
extern "C" void RefreshEditorPlaybackControls(MicrogameEditor *editor,
                                              void *control) {
  s32 flags;
  s32 enableFirst;
  s32 enableSecond;
  s32 visible;
  s32 state;
  s32 channel;
  int objectIndex;
  u16 plays;
  u8 *gameWords;

  if (editor->runtime.paused != 0) {
    SelectFirstEditorTab(editor, 0);
    flags = 0;
    ActivateButtonAndPlaySound(editor, control, 0U, 1, flags);
    if (editor->runtime.time == 0) {
      state = 0;
    } else {
      state = 2;
    }
    ShowPromptTextFromRecord(editor, control, state);
    SetPlaybackSpeedFields(&editor->runtime,
                    (s32)target_022089c4[editor->playbackSpeed]);
    ResumeMicrogame(&editor->runtime);
    editor->controls6488[3].imageF4 = 1;
    SetAnimationActive(&editor->controls2AC8[4], 0);
    SetAnimationActive(&editor->controls2AC8[5], 0);
    SetAnimationActive(&editor->controls2AC8[0], 0);
    SetAnimationActive(&editor->controls2AC8[1], 0);
    SetAnimationActive(&editor->controls2AC8[23], 0);
    SetAnimationActive(&editor->controls2AC8[24], 0);
    SetAnimationActive(&editor->controls2AC8[25], 0);
    editor->widget7CA0[0x20] =
        (u8)(editor->widget7CA0[0x20] | CONTROL_BUSY);
    SetControlVisibility(&editor->controls2AC8[26], 0);
    SetControlVisibility(&editor->controls2AC8[27], 0);
    SetControlVisibility(&editor->controls56C0[8], 1);
    gameWords = EDITED_GAME + GAME_EDIT_TIME;
    plays = *(u16 *)(gameWords + 0xE);  /* the preview play count */
    if ((u32)plays < MAX_PLAYS) {
      *(u16 *)(gameWords + 0xE) = (u16)(plays + 1);
    }
  } else {
    if (control != 0) {
      flags = 0;
      ActivateButtonAndPlaySound(editor, control, 1U, 1, flags);
      ShowPromptTextFromRecord(editor, control, 1);
    }
    PauseMicrogame(&editor->runtime);
    editor->controls6488[3].imageF4 = 0;
    int *const model = &gSaveWriteRecord;
    if (CountActiveMicrogameObjects((s32)(*model)) >= 1) {
      enableFirst = 1;
    } else {
      enableFirst = 0;
    }
    SetAnimationActive(&editor->controls2AC8[4], enableFirst);
    if (CountActiveMicrogameObjects((s32)(*model)) >= 2) {
      enableSecond = 1;
    } else {
      enableSecond = 0;
    }
    SetAnimationActive(&editor->controls2AC8[5], enableSecond);
    SetAnimationActive(&editor->controls2AC8[0], 1);
    SetAnimationActive(&editor->controls2AC8[1], 1);
    SetAnimationActive(&editor->controls2AC8[23], 1);
    SetAnimationActive(&editor->controls2AC8[24], 1);
    SetAnimationActive(&editor->controls2AC8[25], 1);
    editor->widget7CA0[0x20] =
        (u8)(editor->widget7CA0[0x20] & ~CONTROL_BUSY);
    SetControlVisibility(&editor->controls2AC8[26], 1);
    SetControlVisibility(&editor->controls2AC8[27], 1);
    SetControlVisibility(&editor->controls56C0[8], 0);
    channel = 0;
    do {
      NNS_SndPlayerStopSeqByPlayerNo(channel + 0xB, 0);
      channel += 1;
    } while (channel < 4);
    NNS_SndPlayerStopSeqByPlayerNo(0xF, 0);
  }
  SetEditorInputMode1(editor);
  objectIndex = 0;
  /* gScreens[SCREEN_MAIN].unknown14 and the word at 0x4C (wwdiy/microgame_play.h). */
  *(s32 *)((u8 *)&target_020c94f4 + 0x14) = 0;
  *(s32 *)((u8 *)&target_020c94f4 + 0x4C) = 0;
  do {
    /* CONTROL_VISIBLE of controls9468[objectIndex], read with shifts. */
    if ((editor->runtime.paused != 0) ||
        (((u32)(editor->controls9468[objectIndex].flags << 0x1C) >> 0x1F) != 0)) {
      visible = 1;
    } else {
      visible = 0;
    }
    SetControlVisibility(&editor->controls7ED8[objectIndex], visible);
    objectIndex += 1;
  } while (objectIndex < EDITOR_OBJECTS);
  ResetEditorIdleTimer(editor);
}
