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

