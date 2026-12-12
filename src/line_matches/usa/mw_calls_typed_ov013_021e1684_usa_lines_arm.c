/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPreviewEntryAnimations ov013_021e1684_usa_lines
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 gEditLock[];
extern u8 gSaveManagerHigh[];
extern void SetControlVisibility();
extern void SetEntryAnimation();

void ShowPreviewEntryAnimations(undefined *arg0)

{
  if ((*(s32 *)gEditLock) == 1) {
    if (*(short *)(arg0 + 0x265e) == 0) {
      SetControlVisibility(arg0 + 0x5b50,0);
      SetControlVisibility(arg0 + 0x5d98,1);
    }
    SetControlVisibility(arg0 + 0x2ba0,0);
    SetControlVisibility(arg0 + 0x2d10,0);
    SetControlVisibility(arg0 + 0x2e80,0);
    SetControlVisibility(arg0 + 0x5fe0,0);
    SetEntryAnimation(arg0 + 0x5c28,0,4);
    SetEntryAnimation(arg0 + 0x5e70,0,2);
    SetControlVisibility(arg0 + 0x6228,0);
    return;
  }
  if ((*(s32 *)gEditLock) != 2) {
    return;
  }
  if (*(u8 *)((*(s32 *)(gSaveManagerHigh+0xb2c)) + 0xe9) == '\0') {
    return;
  }
  SetControlVisibility(arg0 + 0x6228,0);
  return;
}

