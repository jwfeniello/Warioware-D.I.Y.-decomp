/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTempoIndexDigits ov018_021f3698_usa_ast
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define IsArrangementModeAtMost2 target_021f79a0
#define GetCurrentSoundSelectionByte target_021f78a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;

extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
s32 IsArrangementModeAtMost2(void *);
u8 GetCurrentSoundSelectionByte(void *);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);

void UpdateTempoIndexDigits(void *arg0)
{
  s32 temp_r4;
  void *temp_r0;
  if (IsArrangementModeAtMost2(arg0) != 0)
  {
    return;
  }
  temp_r4 = GetCurrentSoundSelectionByte(arg0) + 6;
  temp_r0 = arg0;
  temp_r0 = temp_r0 + 0xB284;
  if (temp_r4 < 0xA)
  {
    SetControlVisibility(temp_r0, 0);
    SetSpriteAnimationIndex(arg0 + 0xB4BC, (s16) (temp_r4 + 0x185));
    return;
  }
  SetControlVisibility(temp_r0, 1);
  SetSpriteAnimationIndex(arg0 + 0xB34C, (s16) (_s32_div_f(temp_r4, 0xA) + 0x185));
  SetSpriteAnimationIndex(arg0 + 0xB4BC, (s16) (((u32) (((u64) target_020b3f68_pair(temp_r4, 0xA)) >> 32)) + 0x185));
}

