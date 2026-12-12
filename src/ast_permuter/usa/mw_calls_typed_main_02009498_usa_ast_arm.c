/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBufferIfLoaded main_02009498_usa_ast
#define gDmaQueue target_020c88a4
#define FlushAndDmaCopy target_02002b00_a2317996156
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_CopyBufferIfLoaded_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u8 padding_a[6];
    u8 field_10;
};
extern s32 gDmaQueue;

void CopyBufferIfLoaded(struct Data_CopyBufferIfLoaded_arg0 *arg0, s32 arg1)
{
  extern void FlushAndDmaCopy(M2C_UNK *, s32, s32, s32, s32);
  s32 outgoing_0;
  u16 new_var;
  u32 temp_r1;
  if (arg0->field_10 != 0)
  {
    new_var = arg0->field_8;
    temp_r1 = arg0->field_4;
    if ((temp_r1 != 0) && (arg1 != 0))
    {
      outgoing_0 = 1;
      FlushAndDmaCopy(&gDmaQueue, (s32) temp_r1, arg1, new_var, outgoing_0);
    }
  }
}

