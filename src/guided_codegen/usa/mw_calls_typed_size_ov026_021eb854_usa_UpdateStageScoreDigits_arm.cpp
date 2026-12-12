/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStageScoreDigits ov026_021eb854_usa_UpdateStageScoreDigits
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AlignStageScoreDigits target_021eb9d0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
extern void *target_021ed2e0[], *target_021ed2c8[];
extern const short target_021ec928[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, int),
    AlignStageScoreDigits(void *), LoadSceneBackgroundCharData(int, void *, int, int),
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

extern "C" void UpdateStageScoreDigits(u8 *s, int score) {
  if (s[0x43e65]) {
    SetControlVisibility(s + 0x425e4, 1);
    SetControlVisibility(s + 0x42754, 0);
    SetControlVisibility(s + 0x428c4, 0);
    short y = (short)target_021ec928[(*(int *)(s + 0x43E54))];
    *(short *)(s + 0x425f8) = 128;
    *(short *)(s + 0x425fa) = y;
    SetSpriteAnimationIndex(s + 0x426ac, 30);
    return;
  }
  SetSpriteAnimationIndex(s + 272044, (short)(((score / 100) % 10) +
                                      target_021eca24[*(int *)(s + 0x43e54)]));
  SetSpriteAnimationIndex(s + 272412, (short)(((score / 10) % 10) +
                                      target_021eca24[*(int *)(s + 0x43e54)]));
  SetSpriteAnimationIndex(s + 272780, (short)((score % 10) +
                                      target_021eca24[*(int *)(s + 0x43e54)]));
  AlignStageScoreDigits(s);
}
