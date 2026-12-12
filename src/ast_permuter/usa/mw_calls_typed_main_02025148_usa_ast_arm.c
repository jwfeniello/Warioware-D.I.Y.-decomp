/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferReadyToSend main_02025148_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 IsTransferReadyToSend(void *arg0)
{
  u8 value0;
  u8 value1;
  u8 value2;
  u8 value3;
  value0 = *((u8 *) (((u32) arg0) + 0xfdd));
  if (((u32) value0) == ((u32) 0))
  {
    ;
  }
  if ((!(((u32) value0) == ((u32) 0))) || (((u32) (*((u8 *) (((u32) arg0) + 0xfc6)))) != ((u32) 0)))
  {
    return 0;
  }
  value2 = *((u8 *) (((u32) arg0) + 0xfc3));
  if (((u32) value2) == ((u32) 0))
  {
    return 0;
  }
  value3 = *((u8 *) (((u32) arg0) + 0xfc7));
  if (((u32) value3) == ((u32) 0))
  {
  }
  else
  {
  }
  return (((u32) value3) == ((u32) 0)) ? (1) : (0);
}

