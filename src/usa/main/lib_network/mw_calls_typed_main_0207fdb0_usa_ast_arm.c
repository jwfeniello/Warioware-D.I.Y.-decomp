/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK SetIrqDisableBit();
extern u8 target_021cf388;
s32 DisableIrq();
s32 memcmp();

void main_0207fdb0_usa_ast(void *arg0)
{
  s32 var_r5;
  s32 temp_r6;
  u8 *var_r7;
  temp_r6 = DisableIrq();
  var_r7 = &target_021cf388;
  var_r5 = 0;
  loop_1:
  if (((*((u8 *) (((u8 *) var_r7) + 0x5A))) != 0) && (memcmp(var_r7, arg0 + 0x74, 0x20) == 0))
  {
    *((u8 *) (((u8 *) var_r7) + 0x5A)) = 0U;
  }
  else
  {
    var_r5 += 1;
    var_r7 += 0x5C;
    if (var_r5 < 4)
    {
      goto loop_1;
    }
  }

  SetIrqDisableBit(temp_r6);
}

