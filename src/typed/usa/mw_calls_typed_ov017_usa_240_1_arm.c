/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreFrameEditorPanel_021fd548 ov017_021fd548_usa_typed
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define SetModeIfChanged target_020176c4
#define ShowFramePromptText_021fdbf4 target_021fdbf4
#define LoadGraphicsHelpScreen_Restore target_021fe24c
#define SetFrameEditorAnimation target_021fefd0
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateCounterDisplay target_021ff0c4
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
extern signed char * GetMessageString();
extern void SetControlVisibility();
extern void SetModeIfChanged();
extern void ShowFramePromptText_021fdbf4();
extern void LoadGraphicsHelpScreen_Restore();
extern void SetFrameEditorAnimation();
extern void SetFrameEditorPanelCallback();
extern void UpdateCounterDisplay();

void  RestoreFrameEditorPanel_021fd548(void *a1)
{
  char *v2; 

  ShowFramePromptText_021fdbf4(a1);
  LoadGraphicsHelpScreen_Restore((int)a1);
  SetFrameEditorAnimation((int)a1, 1, 0);
  SetFrameEditorPanelCallback((int)a1, 0, 1, 0);
  UpdateCounterDisplay(a1, 0, 1, 0, 0);
  SetControlVisibility((char *)a1 + 64472, 1);
  SetControlVisibility((char *)a1 + 9848, 0);
  SetControlVisibility((char *)a1 + 13744, 0);
  SetControlVisibility((char *)a1 + 26472, 0);
  SetControlVisibility((char *)a1 + 35368, 0);
  SetControlVisibility((char *)a1 + 32576, 0);
  SetControlVisibility((char *)a1 + 39696, 1);
  SetControlVisibility((char *)a1 + 40648, 1);
  SetControlVisibility((char *)a1 + 41600, 1);
  SetControlVisibility((char *)a1 + 43288, 0);
  SetControlVisibility((char *)a1 + 44976, 0);
  SetControlVisibility((char *)a1 + 50104, 0);
  SetControlVisibility((char *)a1 + 61488, 0);
  v2 = GetMessageString((int)((void *)0x21A2760u), 1114118);
  SetModeIfChanged((char *)a1 + 8932, (int)v2);
}

