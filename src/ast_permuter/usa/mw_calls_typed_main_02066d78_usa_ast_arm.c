/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithStride4 target_0204fbf4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 CallWithStride4();
s32 target_02066c40();
s32 target_02066c54();
void target_02066c64();

s32 main_02066d78_usa_ast(void **arg0)
{
  s32 temp_r0;
  void *temp_r4;
  temp_r4 = *arg0;
  *((s32 *) (((u8 *) temp_r4) + 0x5D0)) = 0;
  *((s32 *) (((u8 *) temp_r4) + 0x5CC)) = 0;
  temp_r0 = (*((s32 *) (((u8 *) temp_r4) + 0x5C8)) = CallWithStride4(0x20, 4, target_02066c40, target_02066c54, target_02066c64));
  if (temp_r0 != 0)
  {
    return 1;
  }
  return 0;
}

