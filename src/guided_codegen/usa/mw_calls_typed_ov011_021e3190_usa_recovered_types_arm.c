/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneViewModeControls ov011_021e3190_usa_recovered_types
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ReleaseHandleAlt target_0208c2dc
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern u8 target_020c94f4[];
extern u8 target_0219f0f0[];
extern u8 target_021a0a6c[];
extern u8 target_021a2b3c[];
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void SetControlVisibility();
extern void ReleaseHandleAlt();

void SetSceneViewModeControls(undefined *arg0,uchar arg1)

{
  if (arg1 != '\0') {
    (*(u32 *)(target_020c94f4+0x10)) = 0x10;
    (*(u32 *)(target_020c94f4+0x138)) = 0x10;
    SetControlVisibility(arg0 + 0x27a4,0);
    SetControlVisibility(arg0 + 0x425c,0);
    SetControlVisibility(arg0 + 0x11f64,0);
    SetControlVisibility(arg0 + 0x1248c,0);
    SetControlVisibility(arg0 + 0xb634,0);
    SetControlVisibility(arg0 + 0xd98c,0);
    SetControlVisibility(arg0 + 0x13534,0);
    SetControlVisibility(arg0 + 0x1418c,1);
    SetControlVisibility(arg0 + 0x14790,0);
    SetControlVisibility(arg0 + 0x1486c,0);
    *(*(u16 * *)(target_021a0a6c+0x4)) = 0;
    *(*(u16 * *)(target_021a0a6c+0x1c)) = 0;
    ReleaseHandleAlt((undefined *)((u32)target_0219f0f0),1);
    PlaySoundEffect(arg0 + 0x150c0,0x20);
    if (*(int *)(arg0 + 0x14bf8) != -1) {
      PlaySoundEffectAlt(arg0 + 0x150c8,0x10);
      *(undefined4 *)(arg0 + 0x14bf8) = 0xffffffff;
      *(undefined4 *)(arg0 + 0x14bfc) = 0xffffffff;
    }
    (*(u8 *)(target_021a2b3c+0x5)) = (*(u8 *)(target_021a2b3c+0x5)) & ~0x40u;
    return;
  }
  if (*(int *)(arg0 + 0x15088) == 0) {
    if (!(*(int *)(arg0 + 0x1494c) < 5)) {
      (*(u32 *)(target_020c94f4+0x10)) = 0x13;
    }
    else {
      (*(u32 *)(target_020c94f4+0x10)) = 0x11;
    }
    (*(u32 *)(target_020c94f4+0x138)) = 0x1b;
  }
  else {
    if (!(*(int *)(arg0 + 0x1494c) < 5)) {
      (*(u32 *)(target_020c94f4+0x10)) = 0x16;
    }
    else {
      (*(u32 *)(target_020c94f4+0x10)) = 0x14;
    }
    (*(u32 *)(target_020c94f4+0x138)) = 0x1e;
  }
  SetControlVisibility(arg0 + 0x27a4,1);
  SetControlVisibility(arg0 + 0x425c,1);
  SetControlVisibility(arg0 + 0x11f64,1);
  SetControlVisibility(arg0 + 0x1248c,1);
  SetControlVisibility(arg0 + 0xb634,1);
  SetControlVisibility(arg0 + 0xd98c,1);
  SetControlVisibility(arg0 + 0x13534,1);
  SetControlVisibility(arg0 + 0x1418c,0);
  SetControlVisibility(arg0 + 0x14790,(uint)(byte)arg0[0x14949]);
  u32 call_value_58_0 = (u32)((undefined *)((u32)target_0219f0f0));
  SetControlVisibility(arg0 + 0x1486c,(uint)(byte)arg0[0x1494a]);
  *(*(u16 * *)(target_021a0a6c+0x4)) = 0x7fff;
  *(*(u16 * *)(target_021a0a6c+0x1c)) = 0x7fff;
  ReleaseHandleAlt(call_value_58_0, 0);
  PlaySoundEffect(arg0 + 0x150c0,0x1f);
  (*(u8 *)(target_021a2b3c+0x5)) = (*(u8 *)(target_021a2b3c+0x5)) | 0x40;
  return;
}
