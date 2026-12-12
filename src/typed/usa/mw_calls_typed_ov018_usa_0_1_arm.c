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
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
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

