/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameRandom itcm_01ff8000_usa_call
#define SetRandomSequence itcm_01ff8178_usa_body
#define ConstructImageBuffer_01ff818c itcm_01ff818c_usa_body
#define ConstructImageBuffer itcm_01ff81c4_usa_call
#define DestructImageBuffer itcm_01ff81fc_usa_call
#define ReleaseImageBuffer itcm_01ff8364_usa_call
#define CpuCopyCanvasRangeToVram itcm_01ff8954_usa_call
#define ConstructMicrogameObject itcm_01ff90cc_usa_call
#define DestructMicrogameObject itcm_01ff90e0_usa_call
#define DestructMicrogameRuntime itcm_01ff9ca0_usa_call
#define PauseMicrogame itcm_01ff9e08_usa_call
#define ResumeMicrogame itcm_01ff9e28_usa_call
#define FreeHeapLocked target_0200274c
#define GetGraphicsTileBase target_02008ac0
#define MemCopy32 target_020955c4
#define SeedMicrogameRandomState target_01ff813c
#define ResetMicrogameObjectState target_01ff90e4
#define DestroyArray target_020b6020
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SeedMicrogameRandomState();
extern int ResetMicrogameObjectState();
extern int FreeHeapLocked();
extern int GetGraphicsTileBase();
extern int MemCopy32();
extern int DestroyArray();

u32 * ConstructMicrogameRandom(u32 *a1)
{
  SeedMicrogameRandomState();
  a1[6] = 0;
  a1[7] = 0;
  a1[8] = 0;
  return a1;
}

u32 * SetRandomSequence(u32 *result, int a2, int a3)
{
  result[6] = a2;
  result[7] = a3;
  result[8] = 0;
  return result;
}

void ConstructImageBuffer_01ff818c(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffccu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

void ConstructImageBuffer(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffccu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

u32 * DestructImageBuffer(u32 *a1)
{
  *a1 = 0x20bffccu;
  if ( a1[1] != 0 )
  {
    FreeHeapLocked();
    a1[1] = 0;
  }
  return a1;
}

int  ReleaseImageBuffer(u32 *a1)
{
  if ( a1[1] != 0 )
  {
    FreeHeapLocked();
    a1[1] = 0;
  }
  a1[2] = 0;
  a1[3] = 0;
  a1[4] = 0;
  return 0;
}

int  CpuCopyCanvasRangeToVram(int result, int a2, int a3, int a4, int a5)
{
  int v5;
  int v9;
  int v10;

  v5 = *(u32 *)(result + 4);
  if ( v5 != 0 )
  {
    if ( (a2 & 0x10) != 0 )
    {
      v9 = GetGraphicsTileBase(a2 & 0xFFFFFFDF);
      result = MemCopy32(a3 + v5, a4 + v9, a5);
    }
    if ( (a2 & 0x20) != 0 )
    {
      v10 = GetGraphicsTileBase(a2 & 0xFFFFFFEF);
      return MemCopy32(a3 + v5, a4 + v10, a5);
    }
  }
  return result;
}

int  ConstructMicrogameObject(int a1)
{
  ResetMicrogameObjectState();
  return a1;
}

void DestructMicrogameObject(void)
{
}

int  DestructMicrogameRuntime(int a1)
{
  DestroyArray(a1 + 80, 15, 0x2a14u, 0x1ff90e0u);
  return a1;
}

int  PauseMicrogame(int a1)
{
  *(u8 *)(a1 + 37) = 1;
  return (*(int ( **)(u32))(**(u32 **)(a1 + 4) + 20))(*(u32 *)(a1 + 4));
}

int  ResumeMicrogame(int a1)
{
  *(u8 *)(a1 + 37) = 0;
  return (*(int ( **)(u32))(**(u32 **)(a1 + 4) + 24))(*(u32 *)(a1 + 4));
}
