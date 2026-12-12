/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementBar ov018_021f032c_usa_SelectArrangementBar
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define gMusicSong target_021a2c1c
#define SelectArrangementSlot target_021f6df4
#define IsArrangementMode5 target_021f7928
#define IsArrangementMode1 target_021f7940
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define SetSoundEditorMode target_021f66a4
#define GetTouchPosition target_020059b4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SelectSoundPattern target_021f6550
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define IsArrangementBarEditable target_021f7a8c
#define GetArrangementBarX target_021f44b0
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetPromptTextImmediate target_02039814
#define InitTempoTiming target_020346e8
#define HasActiveSoundPattern target_021f7958
#define DoNothing_021f5ba0 target_021f5ba0
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define RefreshArrangementBarControls_021f3af0 target_021f3af0
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementModeAtMost2 target_021f79a0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
/* One 368-byte widget in the editor's array of arrangement bars. */
struct W {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern short target_0220b5de[]; /* per widget id, stride 32 shorts; [0] = x */
extern const u8 target_0220b5dc[];
extern MusicSong *gMusicSong;
extern int target_021a2c24;
void HideEditorPanelWithMotion(u8 *), PlaySoundEffectAlt(void *, int),
    PlaySoundEffect(void *, int), SetSoundEditorMode(u8 *, int),
    SelectArrangementSlot(u8 *, int, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, unsigned short, int);
int IsArrangementMode5(u8 *), IsArrangementBarEditable(u8 *, int);
short GetArrangementBarX(u8 *, int), GetAbsoluteX(void *),
    GetAbsoluteY(void *);
}
/* Editor fields by offset. */
#define I(o) (*(int *)(editor + (o)))
#define S(o) (*(short *)(editor + (o)))
#define ARRANGEMENT_MODE I(0x1c5cc)  /* IsArrangementMode1/5 compare this */
#define TARGET_SLOT I(0x1c60c)       /* slot under the touch; drop target of a bar drag */
#define DRAG_FROM_SLOT I(0x1c608)    /* bar slot a drag started from */
#define CB(base, o) (*(MemberCallbackRecord *)((base) + (o)))
extern "C" {
extern u8 target_020c97d8[];
unsigned short *GetTouchPosition(void *);
int IsSoundOptionFlag5Clear(u8 *), IsArrangementMode1(u8 *), IsArrangementModeAtMost2(u8 *);
void SetPromptTextImmediate(u8 *, int), SetSpriteAnimationIndex(void *, int);
}
extern "C" {
extern u8 target_021a2b75;
extern int target_021a2c0c;
void SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int),
    InitTempoTiming(void *, int);
}
extern "C" {
extern int target_021a2bf4; /* highlighted slot while in mode 5 */
extern int target_021a2bfc; /* probably the currently selected slot */
int IsSoundPatternInactive_021ed3c8(MusicSong *, int), HasActiveSoundPattern(u8 *);
void SelectSoundPattern(u8 *, int), DoNothing_021f5ba0(u8 *, int),
    UpdateAnimationTimer(void *), SetWidgetPosition(void *, short, short),
    RefreshArrangementBarControls_021f3af0(u8 *);
}

/* Handles a touch on arrangement bar widget `bar` (widget ids 25.. map to
 * slots 0..). In mode 1 it jumps playback to that slot if it is in use; in
 * mode 5 it moves the highlight and cursor widget to it. Otherwise it selects
 * the slot, updates the panel buttons, and, if the bar may be edited, starts
 * dragging it: remembers the touch offset, shows the drag widget and switches
 * the editor to mode 3. */
extern "C" void SelectArrangementBar(u8 *editor, u8 *bar) {
  if (IsArrangementMode1(editor) && !IsArrangementMode5(editor)) {
    int slot = bar[188] - 25;
    if (slot < (u8)gMusicSong->pattern_count) { /* read unsigned, as retail does */
      SelectArrangementSlot(editor, slot, 0);
      target_021a2bfc = slot;
      InitTempoTiming(editor + 0x1c5e4, slot * MUSIC_STEPS);
    }
    return;
  }
  if (IsArrangementMode5(editor)) {
    int slot = bar[188] - 25;
    if (slot != target_021a2bf4) {
      SetEntryAnimation(&((W *)(editor + 0xe66c))[target_021a2bf4], 0, 0);
      target_021a2bf4 = slot;
      SetEntryAnimation(&((W *)(editor + 0xe66c))[slot], 0, 1);
      short x = target_0220b5de[(target_021a2bf4 + 25) * 32];
      short y = GetArrangementBarX(editor, target_021a2bf4);
      MoveWidgetToAbsolutePositionAlt(editor + 0x12cdc, x, y, 8, 4);
      SelectSoundPattern(editor, target_021a2bf4);
      PlaySoundEffect(editor + 0x25a0, 14);
    }
    return;
  }
  int slot = bar[188] - 25;
  TARGET_SLOT = slot;
  if (ARRANGEMENT_MODE == 2 && IsSoundPatternInactive_021ed3c8(gMusicSong, slot))
    return;
  SelectSoundPattern(editor, slot);
  if (ARRANGEMENT_MODE == 2) {
    if (slot != target_021a2bfc)
      PlaySoundEffect(editor + 0x25a0, 14);
    SelectArrangementSlot(editor, slot, 0);
    DoNothing_021f5ba0(editor, slot);
    return;
  }
  if (IsSoundPatternInactive_021ed3c8(gMusicSong, slot)) {
    SetControlVisibility(editor + 0xb844, 1);
    SetControlVisibility(editor + 0xbd6c, 0);
    if (HasActiveSoundPattern(editor))
      SetControlVisibility(editor + 0xb91c, 1);
    else
      SetControlVisibility(editor + 0xb91c, 0);
  } else {
    SetControlVisibility(editor + 0xb844, 0);
    SetControlVisibility(editor + 0xbd6c, 1);
  }
  if (!IsArrangementBarEditable(editor, slot) || !editor[0x22455]) {
    if (slot != target_021a2bfc)
      PlaySoundEffect(editor + 0x25a0, 14);
    SetSoundEditorMode(editor, 0);
    if (!editor[0x22455]) {
      if (IsSoundPatternInactive_021ed3c8(gMusicSong, slot)) {
        SetControlVisibility(editor + 0xb844, 1);
        SetControlVisibility(editor + 0xbd6c, 0);
      } else {
        SetControlVisibility(editor + 0xb844, 0);
        SetControlVisibility(editor + 0xbd6c, 1);
      }
    }
  } else {
    /* Start dragging the bar. */
    PlaySoundEffect(editor + 0x25a0, 14);
    int touchX = GetTouchPosition(target_020c97d8)[0],
        touchY = GetTouchPosition(target_020c97d8)[1];
    short x = GetAbsoluteX(bar), y = GetAbsoluteY(bar);
    I(0x1c618) = touchX - x; /* touch offset inside the bar */
    I(0x1c61c) = touchY - y;
    DRAG_FROM_SLOT = slot;
    SetSoundEditorMode(editor, 3);
    UpdateAnimationTimer(editor + 0x12fe0);
    S(0x12fd0) = x + 10;
    S(0x12fd2) = y;
    SetWidgetPosition(editor + 0x12fbc, 0, 0);
    MemberCallbackRecord a = target_0220a244[55];
    a.encodedThisAdjustment -= 112;
    CB(bar, 0x74) = a;
    MemberCallbackRecord b = target_0220a244[54];
    b.encodedThisAdjustment -= 112;
    CB(bar, 0x5c) = b;
    editor[0x22456] = 1;
    PlaySoundEffect(editor + 0x25a0, 50);
    I(0x2244c) = 0;
    I(0x22450) = 0;
    editor[0x22454] = 0;
    editor[0x12f2a] = 2;
    editor[0xa9ea] = 1;
    editor[0xab5a] = 1;
    editor[0xcbba] = 1;
    editor[0xcd2a] = 1;
    SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x170003));
  }
  if (slot == target_021a2bfc) {
    if (!IsArrangementMode1(editor) && !IsArrangementMode5(editor)) {
      SetSpriteAnimationIndex(editor + 0xdadc, 142);
      SetSpriteAnimationIndex(editor + 0xdc4c, 145);
      editor[0xda40] |= 4;
      editor[0xdbb0] |= 4;
    }
  } else {
    SelectArrangementSlot(editor, slot, 0);
    RefreshArrangementBarControls_021f3af0(editor);
  }
}
