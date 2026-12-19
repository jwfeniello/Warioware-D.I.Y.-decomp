/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetFileRange main_02097ed0_usa
#define ReturnZero_02097ef8 main_02097ef8_usa_call
#define FSi_ReadMemCallback main_02097f58_usa_call
#define FSi_WriteMemCallback main_02097f74_usa_call
#define FSi_ReadMemoryCore main_02097f94_usa_call
#define InitFileStruct main_0209843c_usa_call
#define InitFileHandle main_02098a98_usa_body
#define SetModeByCheck main_02098fe8_usa_call
#define ReturnOne_02099054 main_02099054_usa_call
#define ReturnOne_020990c8 main_020990c8_usa_call
#define ReturnFour main_020990d0_usa
#define CallAndReturnTrue main_020997bc_usa_call
#define DGT_Hash1Reset main_0209986c_usa_body
#define Sha1Init main_02099de0_usa_body
#define MemCopyAsm target_020956d8
#define MI_CpuFill8 target_0209561c
#define FS_NotifyArchiveAsyncEnd target_020989ec
#define FS_EndOverlay target_020996cc
#define GetGlobal021d7020 target_0209dc94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int MI_CpuFill8();
extern int MemCopyAsm();
extern int FS_NotifyArchiveAsyncEnd();
extern int FS_EndOverlay();
extern int GetGlobal021d7020();

u32 ResetFileRange(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x30u);
    *(volatile u32 *)(arg0 + 0x24u) = v0;
    u32 v2 = *(volatile u32 *)(arg0 + 0x30u);
    *(volatile u32 *)(arg0 + 0x2cu) = v2;
    u32 v4 = *(volatile u32 *)(arg0 + 0x34u);
    *(volatile u32 *)(arg0 + 0x28u) = v4;
    u32 v6 = *(volatile u32 *)(arg0 + 0x38u);
    *(volatile u32 *)(arg0 + 0x20u) = v6;
    return 0u;
}

u32 ReturnZero_02097ef8(void)
{
    return 0u;
}

int  FSi_ReadMemCallback(int a1, unsigned int a2, int a3, unsigned int a4)
{
  MemCopyAsm(*(u32 *)(a1 + 40) + a3, a2, a4);
  return 0;
}

int  FSi_WriteMemCallback(int a1, int a2, int a3, unsigned int a4)
{
  MemCopyAsm(a2, *(u32 *)(a1 + 40) + a3, a4);
  return 0;
}

int  FSi_ReadMemoryCore(int a1, unsigned int a2, int a3, unsigned int a4)
{
  MemCopyAsm(a3, a2, a4);
  return 0;
}

int  InitFileStruct(int a1)
{
  MI_CpuFill8((char *)a1, 0, 0x5Cu);
  *(u32 *)(a1 + 16) = 0;
  *(u32 *)(a1 + 12) = 0;
  *(u32 *)(a1 + 24) = 0;
  *(u32 *)(a1 + 20) = 0;
  return 0;
}

u32 * InitFileHandle(u32 *result)
{
  *result = 0;
  result[1] = 0;
  result[7] = 0;
  result[6] = 0;
  result[2] = 0;
  result[4] = 14;
  result[3] = 0;
  return result;
}

int  SetModeByCheck(int *a1)
{
  int v2;

  if ( GetGlobal021d7020() != 0 )
    v2 = 5;
  else
    v2 = 0;
  return FS_NotifyArchiveAsyncEnd(a1, v2);
}

u32 ReturnOne_02099054(void)
{
    return 1u;
}

u32 ReturnOne_020990c8(void)
{
    return 1u;
}

u32 ReturnFour(void)
{
    return 4u;
}

int  CallAndReturnTrue(u32 *a1)
{
  FS_EndOverlay(a1);
  return 1;
}

void DGT_Hash1Reset(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x67452301u;
    *(volatile u32 *)(arg0 + 4u) = 0xefcdab89u;
    *(volatile u32 *)(arg0 + 8u) = 0x98badcfeu;
    *(volatile u32 *)(arg0 + 0xcu) = 0x10325476u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
}

void Sha1Init(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x67452301u;
    *(volatile u32 *)(arg0 + 4u) = 0xefcdab89u;
    *(volatile u32 *)(arg0 + 8u) = 0x98badcfeu;
    *(volatile u32 *)(arg0 + 0xcu) = 0x10325476u;
    *(volatile u32 *)(arg0 + 0x10u) = 0xc3d2e1f0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
}
