/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestStateChange_317C main_02022360_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

s32 RequestStateChange_317C(void *arg0, s8 arg1)
{
  u8 *new_var;
  new_var = (u8 *) arg0;
  if ((arg1 != 0) && ((*((u8 *) (new_var + 0x31F4))) != 0))
  {
    return 1;
  }
  if ((arg1 == 0) && ((*((u8 *) (new_var + 0x31F5))) != 0))
  {
    return 1;
  }
  if ((*((u8 *) (new_var + 0x317C))) == 0)
  {
    *((u8 *) (new_var + 0x317C)) = 1U;
    *((s8 *) (((u8 *) arg0) + 0x317D)) = arg1;
  }
  return 0;
}

