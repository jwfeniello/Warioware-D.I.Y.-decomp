/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSoundEditorMode ov018_021e5934_usa_typed
#define ActivateSoundPanelControl ov018_021e6820_usa_typed
#define ActivateButtonAndPlaySound target_02037bd4
#define StartWidgetMotionAnimated target_0200f954
#define AnimatePromptTextFromTable target_02037cf8
#define StartPanelScrollTracks target_021e01e4
#define RevertPendingScoreEdit target_021e9fbc
#define UpdateTrackIndicatorSprite target_021eb0cc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern void StartWidgetMotionAnimated();
extern void ActivateButtonAndPlaySound();
extern void AnimatePromptTextFromTable();
extern void StartPanelScrollTracks();
extern void RevertPendingScoreEdit();
extern void UpdateTrackIndicatorSprite();

void  ToggleSoundEditorMode(void *a1, void *a2)
{
  (*(u8 *)0x20c0b57u) = (*(u8 *)0x20c0b57u) == 0;
  ActivateButtonAndPlaySound((int)a1, a2, (*(u8 *)0x20c0b57u), 1, (*(u8 *)0x20c0b57u) == 0);
  AnimatePromptTextFromTable(a1, a2, (*(u8 *)0x20c0b57u) == 0, 0);
  UpdateTrackIndicatorSprite(a1);
}

void  ActivateSoundPanelControl(void *a1, void *a2)
{
  ActivateButtonAndPlaySound((int)a1, a2, 0, 1, 0);
  RevertPendingScoreEdit(a1);
  StartWidgetMotionAnimated((char *)a1 + 16668);
  *((u8 *)a1 + 16712) &= ~1u;
  *((u32 *)a1 + 44509) = 0;
  StartPanelScrollTracks(a1);
}

