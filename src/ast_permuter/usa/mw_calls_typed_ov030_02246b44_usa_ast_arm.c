/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRequestQueue target_02245d60
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 SetRequestQueue();
extern s32 target_02245f6c();
extern s32 target_02245f80();
extern s32 target_02255850;
void target_02246050();

s32 ov030_02246b44_usa_ast(void *arg0)
{
  s32 temp_r0;
  if ((*((s32 *) (((u8 *) arg0) + 0))) != 0)
  {
    target_02255850 = 0xB;
    return -1;
  }
  if (((*((s32 *) (((u8 *) arg0) + 0x40))) == 1) && ((*((s32 *) (((u8 *) arg0) + 0x38))) == 0))
  {
    target_02255850 = 0xB;
    return -1;
  }
  target_02245f6c();
  temp_r0 = SetRequestQueue(arg0);
  if (!(temp_r0 < 0))
  {
    *((s32 *) (((u8 *) arg0) + 0)) = 1;
    target_02246050();
  }
  else
  {
    target_02255850 = 1;
  }
  target_02245f80();
  return temp_r0;
}

