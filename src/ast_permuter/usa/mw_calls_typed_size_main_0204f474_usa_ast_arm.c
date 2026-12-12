/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructObjectArray3 main_0204f474_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

extern M2C_UNK target_020c29cc;

void ConstructObjectArray3(void *arg0)
{
  s32 var_r3;
  void *temp_r1;
  var_r3 = 0;
  *((M2C_UNK **) (((u8 *) arg0) + 0)) = &target_020c29cc;
  *((s8 *) (((u8 *) arg0) + 4)) = 0;
  *((s32 *) (((u8 *) arg0) + 8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xC)) = 0;
  do
  {
    temp_r1 = arg0 + (var_r3 * 4);
    *((s32 *) (((u8 *) temp_r1) + 0x10)) = 0;
    var_r3 += 1;
  }
  while (var_r3 < 3);
}

