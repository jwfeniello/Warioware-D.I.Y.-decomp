/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsWirelessPeerIdle main_0201d4bc_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u8 target_021a2b34[];

s32 IsWirelessPeerIdle(void *arg0)
{
  u8 value0;
  u32 value1;
  u32 value2;
  u8 value3;
  value0 = *((u8 *) (((u32) arg0) + 0x4));
  value1 = *((u32 *) ((u32) target_021a2b34));
  if (((u32) value0) < ((u32) 0x10u))
  {
    value2 = *((u32 *) (value1 + 0x23cc));
    if (((u32) value2) == ((u32) 0))
    {
      ;
    }
    if ((((u32) value2) == ((u32) 0)) && (((u32) (*((u8 *) (value1 + 0x23bf)))) == ((u32) 0)))
    {
      return 1;
    }
  }
  return 0;
}

