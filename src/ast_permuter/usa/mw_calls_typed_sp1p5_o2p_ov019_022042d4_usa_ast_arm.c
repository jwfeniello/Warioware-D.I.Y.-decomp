/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorFrameButtons ov019_022042d4_usa_ast
#define SetEntryAnimation target_02011960
#define GetSpriteTileNumber target_0200aa84
#define GetObjectAnimationByte16 target_02031458
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK target_021cad24;
s32 GetSpriteTileNumber(void *);
s32 GetObjectAnimationByte16(s32, s32, s32);
void FillBufferRange(void *, s32);
void CopyTilesWithDefault(void *, s32, s32);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);

void RefreshEditorFrameButtons(void *arg0, s32 arg1)
{
  s32 temp_r8;
  s32 var_r2;
  s32 var_r9;
  FillBufferRange(arg0 + 0x2898, 1);
  CopyTilesWithDefault(arg0 + 0x2898, 0x28, GetSpriteTileNumber(arg0 + 0xE8D0) << 7);
  *((s32 *) (((u8 *) arg0) + 0xFE34)) = 0;
  SetEntryAnimation(arg0 + 0x10630, 0, arg1);
  SetControlVisibility(arg0 + 0x10630, 1);
  temp_r8 = GetObjectAnimationByte16(*((s32 *) (((u8 *) (&target_021cad24)) + 0xB2C)), *((s32 *) (((u8 *) arg0) + 0x2B768)), *((s32 *) (((u8 *) arg0) + 0x2B818)));
  var_r9 = 0;
  do
  {
    if (var_r9 < temp_r8)
    {
      var_r2 = 0;
    }
    else
    {
      var_r2 = 8;
    }
    SetEntryAnimation((void *) (((var_r9 + 6) * 0x170) + ((s32) (arg0 + 0xFF00))), 0, var_r2);
    var_r9 += 1;
  }
  while (var_r9 < 4);
  SetEntryAnimation(arg0 + 0x10D60, 0, *((s32 *) (((u8 *) arg0) + 0x2B7FC)));
}

