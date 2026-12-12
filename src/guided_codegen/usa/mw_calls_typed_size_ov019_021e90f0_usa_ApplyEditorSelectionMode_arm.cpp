/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyEditorSelectionMode ov019_021e90f0_usa_ApplyEditorSelectionMode
#define SetEditorControlByIndex target_02206510
#define NextMicrogameRandomValue target_01ff8024
#define MoveSpriteToObjectPos target_0200f144
#define SetControlVisibility target_0200ea20
#define StartEditorObjectMotionPreview target_021f908c
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_0220b5e0[];
extern u8 target_01ffe200[];
int SetEditorControlByIndex(u8 *, int, int, int), NextMicrogameRandomValue(u8 *);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetControlVisibility(u8 *, int),
    StartEditorObjectMotionPreview(u8 *), PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}
#define I(n) (*(int *)(s + (n)))

extern "C" void ApplyEditorSelectionMode(u8 *s, u8 *w) {
  if (SetEditorControlByIndex(s, I(0x2b768), I(0x2b76c), I(0x2b808)))
    return;
  I(0x2b820) = w[188];
  MoveSpriteToObjectPos(s + 0x21150, w, 8, 4);
  switch (I(0x2b730)) {
  case 40:
  case 55:
    I(0xf37c) = 0;
    SetControlVisibility(s + 0xf370, 0);
    *(Callback *)(s + 0xf3cc) = static_cast<Callback>(target_0220b5e0[95]);
    break;
  case 52:
    *(short *)(s + I(0x2b768) * 0x2a14 + 0x2ba30) =
        NextMicrogameRandomValue(target_01ffe200);
    *(int *)(s + I(0x2b768) * 0x2a14 + 0x2ba08) = I(0x2b820);
    StartEditorObjectMotionPreview(s);
    break;
  }
  PlaySoundEffect(s + 0x29d8, 14);
  ResetEditorIdleTimer(s);
}
