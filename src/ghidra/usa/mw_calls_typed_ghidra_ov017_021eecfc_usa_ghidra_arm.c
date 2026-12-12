/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideControlAndSetEntryAnimation_021eecfc ov017_021eecfc_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 target_022007f0[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();

void HideControlAndSetEntryAnimation_021eecfc(undefined *arg0,undefined *arg1)

{
  SetControlVisibility(arg1,0);
  SetSpriteAnimationIndex(arg0 + 0xd980,*(short *)(&(*(u8 *)target_022007f0) + *(short *)(arg0 + 0x2c62) * 0x40));
  return;
}

