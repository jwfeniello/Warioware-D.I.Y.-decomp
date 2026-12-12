/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PropagateObjectRuleFlags itcm_01ffde6c_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

void target_01ffde6c();

void PropagateObjectRuleFlags(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_lr;
  s32 temp_r1;
  s32 temp_r3;
  s32 temp_r4_2;
  u16 temp_r4;
  temp_r3 = (arg1 * 0x2A14) + arg0;
  if ((*((u8 *) (((u8 *) temp_r3) + 0x50))) == 0)
  {
    return;
  }
  if ((*((s32 *) (((u8 *) temp_r3) + 0x68))) != 1)
  {
    return;
  }
  temp_r1 = *((s32 *) (((u8 *) temp_r3) + 0x70));
  temp_r4 = 1 << temp_r1;
  temp_r4_2 = arg2 * 2;
  if ((*((u16 *) (((u8 *) (arg0 + (arg2 * 2))) + 0x2777C))) & temp_r4)
  {
    return;
  }
  temp_lr = arg0 + 0x2777C;
  *((u16 *) (((u8 *) temp_lr) + temp_r4_2)) |= temp_r4;
  target_01ffde6c(arg0, temp_r1, arg2);
}

