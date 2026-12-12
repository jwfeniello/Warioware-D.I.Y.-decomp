/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragPlaybackPitchSlider ov027_021dfd40_usa_DragPlaybackPitchSlider
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define gSaveManagerHigh target_021cad24
#define ApplyPitchScale target_0203465c
#define RefreshSignedLevelIndicator target_021e1310
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 gTouchInput[], gSaveManagerHigh[];
u16 *GetTouchPosition(u8 *);
int ApplyPitchScale(int, int);
void RefreshSignedLevelIndicator(u8 *), PlaySoundEffect(u8 *, int);
}

extern "C" void DragPlaybackPitchSlider(u8 *s, u8 *slider) {
  int delta = *GetTouchPosition(gTouchInput) - (*(int *)(s + 0xd184));
  int x = (*(int *)(s + 0xd190)) + delta;
  if (x > 158)
    x = 158;
  if (x < 98)
    x = 98;
  if ((*(int *)(s + 0xd190)) < 126 && x > 128) {
    if (x < 140)
      x = 128 + (x - 128) / 4;
    else {
      (*(int *)(s + 0xd184)) = *GetTouchPosition(gTouchInput);
      (*(int *)(s + 0xd190)) = x;
    }
  }
  if ((*(int *)(s + 0xd190)) > 130 && x < 128) {
    if (x > 116)
      x = 128 + (x - 128) / 4;
    else {
      (*(int *)(s + 0xd184)) = *GetTouchPosition(gTouchInput);
      (*(int *)(s + 0xd190)) = x;
    }
  }
  *(short *)(slider + 20) = x;
  int prev = (*(int *)(s + 0xd1d0));
  if (x < 126)
    (*(int *)(s + 0xd1d0)) = (x - 126) / 2;
  else if (x > 130)
    (*(int *)(s + 0xd1d0)) = (x - 130) / 2;
  else
    (*(int *)(s + 0xd1d0)) = 0;
  if ((*(int *)(s + 0xd1d0)) < -12)
    (*(int *)(s + 0xd1d0)) = -12;
  if ((*(int *)(s + 0xd1d0)) > 12)
    (*(int *)(s + 0xd1d0)) = 12;
  int tempo = (*(u8 **)(gSaveManagerHigh + 0xb2c))[257];
  *(int *)(s + 0xd1ac) = ApplyPitchScale(tempo == -1 ? 120 : tempo * 10 + 60,
                                         (*(int *)(s + 0xd1d0)));
  RefreshSignedLevelIndicator(s);
  if (prev != (*(int *)(s + 0xd1d0)))
    PlaySoundEffect(s + 0xd154, 58);
}
