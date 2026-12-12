/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectCapacityDigits ov012_021e85ec_usa_UpdateObjectCapacityDigits
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define GetObjectTotalCapacity target_02031188
#define GetObjectAnimationCapacity target_02031200
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Flags {
  u8 low : 3, enabled : 1, rest : 4;
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c98;
int GetObjectTotalCapacity(u8 *, int);
int GetObjectAnimationCapacity(u8 *, int, int);
long long _s32_div_f(int, int);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int),
    SetSpriteAnimationIndex(u8 *, short);
}

extern "C" void UpdateObjectCapacityDigits(u8 *scene) {
  int count;
  int i;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  count = GetObjectTotalCapacity(*owner, target_021a2c98);
  if (((Flags *)(scene + 0x63ec))->enabled) {
    count = 0;
    for (i = 0; i < 4; i++)
      if ((scene + i)[0x1e828])
        count += GetObjectAnimationCapacity(*owner, target_021a2c98, i);
  }
  SetEntryAnimation(scene + 0xd134, 0, ((Flags *)(scene + 0x63ec))->enabled != 0);
  if (!((Flags *)(scene + 0x63ec))->enabled && !count)
    count = *(int *)(scene + 0x1e814);
  SetControlVisibility(scene + 53556, count ? 1 : 0);
  SetControlVisibility(scene + 53924, count ? 1 : 0);
  SetControlVisibility(scene + 54292, count ? 1 : 0);
  SetControlVisibility(scene + 54660, count ? 1 : 0);
  if (!count)
    return;
  SetSpriteAnimationIndex(scene + 54124,
                  (short)((int)(_s32_div_f(count, 10) >> 32) + 147));
  SetSpriteAnimationIndex(
      scene + 54492,
      (short)((int)(_s32_div_f((int)_s32_div_f(count, 10), 10) >>
                    32) +
              147));
  SetSpriteAnimationIndex(
      scene + 54860,
      (short)((int)(_s32_div_f((int)_s32_div_f(count, 100), 10) >>
                    32) +
              147));
  SetControlVisibility(scene + 0xd2a4, 1);
  SetControlVisibility(scene + 0xd414, count >= 10);
  SetControlVisibility(scene + 0xd584, count >= 100);
}
