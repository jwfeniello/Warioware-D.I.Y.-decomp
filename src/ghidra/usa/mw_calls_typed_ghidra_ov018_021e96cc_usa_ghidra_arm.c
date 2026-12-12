/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideControlAndSetEntryAnimation_021e96cc ov018_021e96cc_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 target_021fb3a0[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();

void HideControlAndSetEntryAnimation_021e96cc(undefined *arg0,undefined *arg1)

{
  SetControlVisibility(arg1,0);
  SetSpriteAnimationIndex(arg0 + 0xad9c,*(short *)(&(*(u8 *)target_021fb3a0) + *(short *)(arg0 + 0x26c2) * 0x40));
  return;
}

