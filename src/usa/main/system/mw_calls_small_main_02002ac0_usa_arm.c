/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlushAndDmaFill32 main_02002ac0_usa_call
#define FlushAndDmaCopy main_02002b00_usa_call
#define FlushAndDmaFill16 main_02002b4c_usa_call
#define DC_FlushRange target_02093e28
#define MI_DmaFill32 target_02094eec
#define MI_DmaCopy32 target_02094f6c
#define MI_DmaFill16 target_02094fdc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DC_FlushRange();
extern int MI_DmaFill32();
extern int MI_DmaCopy32();
extern int MI_DmaFill16();

int  FlushAndDmaFill32(int a1, int a2, int a3, int a4, char a5)
{
  if ( a5 != 0 )
    DC_FlushRange(a2, a4);
  return MI_DmaFill32(3, a2, a3, a4);
}

int  FlushAndDmaCopy(int a1, int a2, int a3, int a4, char a5)
{
  if ( a5 != 0 )
  {
    DC_FlushRange(a2, a4);
    DC_FlushRange(a3, a4);
  }
  return MI_DmaCopy32(3, a2, a3, a4);
}

int  FlushAndDmaFill16(int a1, int a2, int a3, int a4, char a5)
{
  if ( a5 != 0 )
    DC_FlushRange(a2, a4);
  return MI_DmaFill16(3, a2, a3, a4);
}
