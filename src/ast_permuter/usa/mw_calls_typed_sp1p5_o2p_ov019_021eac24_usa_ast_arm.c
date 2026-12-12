/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationFrameButtonStates ov019_021eac24_usa_ast
#define GetObjectAnimationByte16 target_02031458
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define RefreshAnimationFrameControls target_021f9654
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK target_021cad24;
s32 GetObjectAnimationByte16(s32, s32, s32);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void RefreshAnimationFrameControls(void *);

void UpdateAnimationFrameButtonStates(void *arg0, void *arg1)
{
  s32 temp_r2;
  s32 temp_r8;
  s32 temp_r9;
  s32 var_r10;
  s32 var_r2;
  if ((((u32) ((*((u8 *) (((u8 *) arg1) + 0x20))) << 0x1C)) >> 0x1F) == 0)
  {
    return;
  }
  if ((((u32) ((*((u8 *) (((u8 *) arg0) + 0x10650))) << 0x1C)) >> 0x1F) != 0)
  {
    temp_r2 = *((s32 *) (((u8 *) arg1) + 0xC));
    if (((s32) (((s32) (temp_r2 + (((u32) (temp_r2 >> 0xB)) >> 0x14))) >> 0xC)) <= 0x14)
    {
      return;
    }
    RefreshAnimationFrameControls(arg0);
    SetControlVisibility(arg0 + 0x10630, 0);
    return;
  }
  temp_r8 = *((s32 *) (((u8 *) arg0) + 0x10FB8));
  temp_r9 = GetObjectAnimationByte16(*((s32 *) (((u8 *) (&target_021cad24)) + 0xB2C)), *((s32 *) (((u8 *) arg0) + 0x2B768)), *((s32 *) (((u8 *) arg0) + 0x2B818)));
  var_r10 = 0;
  do
  {
    if (var_r10 == temp_r8)
    {
      var_r2 = 4;
    }
    else
      if (var_r10 < temp_r9)
    {
      var_r2 = 0;
    }
    else
    {
      var_r2 = 8;
    }
    SetEntryAnimation((void *) (((var_r10 + 6) * 0x170) + ((s32) (arg0 + 0xFF00))), 0, var_r2);
    var_r10 += 1;
  }
  while (var_r10 < 4);
}

