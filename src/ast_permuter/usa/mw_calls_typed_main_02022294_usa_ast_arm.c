/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestStateChange_3149 main_02022294_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

s32 RequestStateChange_3149(void *arg0, s8 arg1)
{
  u8 *new_var;
  if ((arg1 != 0) && ((*((u8 *) (((u8 *) arg0) + 0x31E4))) != 0))
  {
    return 1;
  }
  new_var = (u8 *) arg0;
  if ((arg1 == 0) && ((*((u8 *) (new_var + 0x31E5))) != 0))
  {
    return 1;
  }
  if ((*((u8 *) (new_var + 0x3149))) == 0)
  {
    *((u8 *) (new_var + 0x3149)) = 1U;
    *((s8 *) (new_var + 0x314A)) = arg1;
  }
  return 0;
}

