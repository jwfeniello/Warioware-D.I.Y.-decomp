/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuSlotZoomButton ov002_021e3768_usa_typed
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimateMenuSlotTransition target_021e59cc
#define ShowMenuEntryControl target_021e647c
#define StartMenuZoom target_021eb2c8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern void SetControlVisibility();
extern void SetEntryAnimation();
extern void ActivateButtonAndPlaySound();
extern void AnimateMenuSlotTransition();
extern void ShowMenuEntryControl();
extern void StartMenuZoom();

void  HandleMenuSlotZoomButton(void *a1, int a2)
{
  *((u8 *)a1 + 187474) |= 4u;
  *((u8 *)a1 + 187475) &= ~2u;
  SetEntryAnimation((char *)a1 + 65796, 0, 0);
  SetControlVisibility((char *)a1 + 19540, 0);
  SetControlVisibility((char *)a1 + 25644, 0);
  AnimateMenuSlotTransition(a1, 0);
  ShowMenuEntryControl(a1, (*(u32 *)0x21a2be0u) + 5, 0);
  StartMenuZoom(a1, 0x2000, 4096, 3);
  ActivateButtonAndPlaySound((int)a1, (void *)a2, 0, 1, 0);
}

