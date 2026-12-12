/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AlignStageScoreDigits ov026_021eb9d0_usa_AlignStageScoreDigits
#define SetControlVisibility target_0200ea20
#define SetSpritePosition_021eb9c4 target_021eb9c4
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
extern void *target_021ed2e0[], *target_021ed2c8[];
extern const short target_021ec928[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, int),
    target_021eb9d0(void *), LoadSceneBackgroundCharData(int, void *, int, int),
    LoadTileResourceAt(void *, int, void *);
}
struct Position {
  short x, y;
};
static inline void setPosition(Position *p, short x, short y) {
  p->x = x;
  p->y = y;
}

extern "C" const short target_021eca24[];

extern "C" {
extern const short target_021eca30[];
void SetSpritePosition_021eb9c4(void *, short, short);
}

extern "C" void AlignStageScoreDigits(u8 *s) {
  if (s[0x43e65]) {
    SetControlVisibility(s + 0x425e4, 1);
    SetControlVisibility(s + 0x42754, 0);
    SetControlVisibility(s + 0x428c4, 0);
    short y = (short)target_021ec928[(*(int *)(s + 0x43E54))];
    *(short *)(s + 0x425f8) = 128;
    *(short *)(s + 0x425fa) = y;
    return;
  }
  if (*(int *)(s + 0x43e54) != 4) {
    short shown = *(short *)(s + 0x42724);
    short zero = target_021eca24[*(int *)(s + 0x43e54)];
    if (zero == shown) {
      SetControlVisibility(s + 0x425e4, 0);
      short shown = *(short *)(s + 0x42894);
      short zero = target_021eca24[*(int *)(s + 0x43e54)];
      if (zero == shown) {
        SetControlVisibility(s + 0x42754, 0);
        SetControlVisibility(s + 0x428c4, 1);
        {
          short y = target_021ec928[*(int *)(s + 0x43e54)], x = 128;
          *(short *)(s + 272600) = x;
          *(short *)(s + 272602) = y;
        }
        return;
      }
      SetControlVisibility(s + 0x42754, 1);
      {
        short y = target_021ec928[*(int *)(s + 0x43e54)],
              x = 128 - target_021eca30[*(int *)(s + 0x43e54)] / 2;
        *(short *)(s + 272232) = x;
        *(short *)(s + 272234) = y;
      }
      SetControlVisibility(s + 0x428c4, 1);
      {
        short y = target_021ec928[*(int *)(s + 0x43e54)],
              x = 128 + target_021eca30[*(int *)(s + 0x43e54)] / 2;
        *(short *)(s + 272600) = x;
        *(short *)(s + 272602) = y;
      }
      return;
    }
    for (int i = 0; i < 3; ++i) {
      u8 *w = s + 0x425e4 + i * 368;
      int style = *(int *)(s + 0x43e54);
      short space = target_021eca30[style], y = target_021ec928[style];
      SetSpritePosition_021eb9c4(w, (short)(space * (i - 1) + 128), y);
      SetControlVisibility(w, 1);
    }
    return;
  }
  for (int i = 0; i < 3; ++i) {
    u8 *w = s + 0x425e4 + i * 368;
    int style = *(int *)(s + 0x43e54);
    short space = target_021eca30[style], y = target_021ec928[style];
    SetSpritePosition_021eb9c4(w, (short)(space * (i - 1) + 128), y);
    SetControlVisibility(w, 1);
  }
}
