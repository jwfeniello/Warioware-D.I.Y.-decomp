/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunPendingDmaFill main_02004d94_usa_ast
#define DmaFillWords32 target_02095408
#define DmaFillHalfwords16 target_02095468
#define MI_StopDma target_0209528c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 DmaFillWords32(u32, s32, s32, u32);
extern u32 DmaFillHalfwords16(u32, s32, s32, u32);
extern void MI_StopDma(u32);

void RunPendingDmaFill(void *arg0)
{
  u8 value0;
  u8 value1;
  u32 value2;
  u32 value3;
  u32 value4;
  u32 value6;
  MI_StopDma(0);
  value0 = *((u8 *) (((u32) arg0) + 0x258));
  if (value0 == 0)
  {
    return;
  }
  value1 = *((u8 *) (((u32) arg0) + 0x259));
  ;
  ;
  if (value1 != 0)
  {
    value4 = *((u32 *) (((u32) arg0) + 0x264));
    DmaFillHalfwords16(0, *((u32 *) (((u32) arg0) + 0x25c)), *((u32 *) (((u32) arg0) + 0x260)), value4);
    return;
  }
  value6 = *((u32 *) (((u32) arg0) + 0x264));
  DmaFillWords32(0, *((u32 *) (((u32) arg0) + 0x25c)), *((u32 *) (((u32) arg0) + 0x260)), value6);
  return;
}

