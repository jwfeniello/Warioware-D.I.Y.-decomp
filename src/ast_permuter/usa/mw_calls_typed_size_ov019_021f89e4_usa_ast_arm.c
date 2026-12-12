/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSelectedObjectIcon ov019_021f89e4_usa_ast
#define SetControlVisibility target_0200ea20
#define IsObjectRuleSlotUsed target_02030a34
#define GetObjectAnimationByte target_02030fec
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 IsObjectRuleSlotUsed(u32, u32, u32);
extern u32 GetObjectAnimationByte(u32, u32);
extern u8 target_021cb850[];
extern void SetSpriteAnimationIndex(u32, u32);
extern void SetControlVisibility(u32, u32);
extern void MoveControlToControl(u32, u32);

void UpdateSelectedObjectIcon(void *arg0)
{
  u32 value0;
  u32 result2;
  u32 result6;
  u32 new_var;
  value0 = *((u32 *) (((u32) arg0) + 0x2b814));
  new_var = (u32) arg0;
  if (((u32) value0) != ((u32) 0xffffffffu))
  {
    result2 = IsObjectRuleSlotUsed(*((u32 *) ((u32) target_021cb850)), value0, 0);
    if (((u32) result2) != ((u32) 0))
    {
      MoveControlToControl(new_var + 0x7d68, ((*((u32 *) (new_var + 0x2b814))) * 0x118u) + (new_var + 0x5db98));
      result6 = GetObjectAnimationByte(*((u32 *) ((u32) target_021cb850)), *((u32 *) (new_var + 0x2b814)));
      SetSpriteAnimationIndex(new_var + 0x7e30, ((s32) ((result6 + 0x4d) << 0x10u)) >> 0x10u);
      SetControlVisibility(((u32) arg0) + 0x7d68, 1);
      return;
    }
  }
  SetControlVisibility(new_var + 0x7d68, 0);
  return;
}

