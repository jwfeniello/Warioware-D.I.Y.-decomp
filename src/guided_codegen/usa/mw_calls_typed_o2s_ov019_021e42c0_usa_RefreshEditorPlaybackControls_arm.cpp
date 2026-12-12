/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorPlaybackControls ov019_021e42c0_usa_RefreshEditorPlaybackControls
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define CountActiveMicrogameObjects target_020313b4
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowPromptTextFromRecord target_02037d3c
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define StartPlaybackVirtual target_01ff9e08
#define StopPlaybackVirtual target_01ff9e28
#define ResetEditorIdleTimer target_02039d3c
#define SetPlaybackSpeedFields target_021e45fc
#define SelectFirstEditorTab target_021e8274
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned u32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern u32 target_022089c4[];
int StartPlaybackVirtual(u8 *);
int StopPlaybackVirtual(u8 *);
int SetControlVisibility(void *, int);
int SetAnimationActive(u8 *, int);
int CountActiveMicrogameObjects(int);
int ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
int ShowPromptTextFromRecord(u8 *, u8 *, int);
int ResetEditorIdleTimer(u8 *);
int NNS_SndPlayerStopSeqByPlayerNo(int, int);
extern int target_020c94f4;
extern int target_021cad24;
extern int target_021cb850;
int SetPlaybackSpeedFields(u8 *, int);
int SelectFirstEditorTab(u8 *, int);
int SetEditorInputMode1(u8 *);
}
struct PlaybackState {
  u8 gap[0x9c1];
  u8 active;
  u8 gap2[6];
  int mode;
};

extern "C" void RefreshEditorPlaybackControls(u8 *editor,
                                                                 u8 *control) {
  s32 flags;
  s32 enableFirst;
  s32 enableSecond;
  s32 visible;
  s32 state;
  s32 channel;
  int objectIndex;
  u16 plays;
  u8 *scriptState;

  if (((PlaybackState *)(editor + 0x2b000))->active != 0) {
    SelectFirstEditorTab(editor, 0);
    flags = 0;
    ActivateButtonAndPlaySound(editor, control, 0U, 1, flags);
    if (((PlaybackState *)(editor + 0x2b000))->mode == 0) {
      state = 0;
    } else {
      state = 2;
    }
    ShowPromptTextFromRecord(editor, control, state);
    SetPlaybackSpeedFields(editor + 0x2B99C,
                    (s32)target_022089c4[M2C_FIELD(editor, s32 *, 0x2B748)]);
    StopPlaybackVirtual(editor + 0x2B99C);
    M2C_FIELD(editor, s32 *, 0x69CC) = 1;
    SetAnimationActive(editor + 0x3088, 0);
    SetAnimationActive(editor + 0x31F8, 0);
    SetAnimationActive(editor + 0x2AC8, 0);
    SetAnimationActive(editor + 0x2C38, 0);
    SetAnimationActive(editor + 0x4BD8, 0);
    SetAnimationActive(editor + 0x4D48, 0);
    SetAnimationActive(editor + 0x4EB8, 0);
    M2C_FIELD(editor, u8 *, 0x7CC0) =
        (u8)(M2C_FIELD(editor, u8 *, 0x7CC0) | 0x80);
    SetControlVisibility(editor + 0x5028, 0);
    SetControlVisibility(editor + 0x5198, 0);
    SetControlVisibility(editor + 0x6240, 1);
    scriptState = M2C_FIELD(&target_021cad24, u8 **, 0xB2C) + 0xEA6C;
    plays = M2C_FIELD(scriptState, u16 *, 0xE);
    if ((u32)plays < 0x320U) {
      M2C_FIELD(scriptState, u16 *, 0xE) = (u16)(plays + 1);
    }
  } else {
    if (control != 0) {
      flags = 0;
      ActivateButtonAndPlaySound(editor, control, 1U, 1, flags);
      ShowPromptTextFromRecord(editor, control, 1);
    }
    StartPlaybackVirtual(editor + 0x2B99C);
    M2C_FIELD(editor, s32 *, 0x69CC) = 0;
    int *const model = &target_021cb850;
    if (CountActiveMicrogameObjects((s32)(*model)) >= 1) {
      enableFirst = 1;
    } else {
      enableFirst = 0;
    }
    SetAnimationActive(editor + 0x3088, enableFirst);
    if (CountActiveMicrogameObjects((s32)(*model)) >= 2) {
      enableSecond = 1;
    } else {
      enableSecond = 0;
    }
    SetAnimationActive(editor + 0x31F8, enableSecond);
    SetAnimationActive(editor + 0x2AC8, 1);
    SetAnimationActive(editor + 0x2C38, 1);
    SetAnimationActive(editor + 0x4BD8, 1);
    SetAnimationActive(editor + 0x4D48, 1);
    SetAnimationActive(editor + 0x4EB8, 1);
    M2C_FIELD(editor, u8 *, 0x7CC0) =
        (u8)(M2C_FIELD(editor, u8 *, 0x7CC0) & ~0x80);
    SetControlVisibility(editor + 0x5028, 1);
    SetControlVisibility(editor + 0x5198, 1);
    SetControlVisibility(editor + 0x6240, 0);
    channel = 0;
    do {
      NNS_SndPlayerStopSeqByPlayerNo(channel + 0xB, 0);
      channel += 1;
    } while (channel < 4);
    NNS_SndPlayerStopSeqByPlayerNo(0xF, 0);
  }
  SetEditorInputMode1(editor);
  objectIndex = 0;
  M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 0;
  M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 0;
  do {
    if ((((PlaybackState *)(editor + 0x2b000))->active != 0) ||
        (((u32)(M2C_FIELD(((objectIndex * 0x170) + (s32)editor), u8 *, 0x9488)
                << 0x1C) >>
          0x1F) != 0)) {
      visible = 1;
    } else {
      visible = 0;
    }
    SetControlVisibility((void *)((objectIndex * 0x170) + (s32)(editor + 0x7ED8)),
                    visible);
    objectIndex += 1;
  } while (objectIndex < 0xF);
  ResetEditorIdleTimer(editor);
}
