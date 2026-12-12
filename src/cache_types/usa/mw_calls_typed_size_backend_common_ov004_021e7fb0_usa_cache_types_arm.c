/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuTransitionOnce ov004_021e7fb0_usa_cache_types
#define ResetMenuSoundState target_02005f8c
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 target_020ca010[];
extern void ResetMenuSoundState();
extern void ActivateButtonAndPlaySound();

void StartMenuTransitionOnce(signed char *arg0,undefined *arg1)

{
  if (*(int *)(arg0 + 0x2b44) == 0) {
    ActivateButtonAndPlaySound(arg0,arg1,'\0',1,0);
    *(undefined4 *)(arg0 + 0x2b44) = *(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x20);
    arg0[0x2b42] = 0xee;
    ResetMenuSoundState((undefined *)((u32)target_020ca010),0x10);
  }
  return;
}
