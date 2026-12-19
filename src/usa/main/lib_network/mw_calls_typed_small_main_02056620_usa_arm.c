/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrayFree target_0204f7b8
#define ArrayLength target_0204f800
#define ArrayAppend target_0204f834
#define gsifree target_0205122c
#define ghiAppendDataToBuffer target_02056f1c
#define ghttpPostExA target_0205a278
#define ghiPostGetNoFilesContentLength target_0205a7b4
#define ghiPostGetHasFilesContentLength target_0205a84c
#define OS_SPrintf target_02092cbc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ArrayFree();
extern int ArrayLength();
extern int ArrayAppend();
extern int gsifree();
extern int ghiAppendDataToBuffer();
extern int ghttpPostExA();
extern int target_0205a610();
extern int target_0205a620();
extern int ghiPostGetNoFilesContentLength();
extern int ghiPostGetHasFilesContentLength();
extern int OS_SPrintf();

u32 main_02056620_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 8u) = (~0u);
    *(volatile u32 *)(arg0 + 0xcu) = (~0u);
    return 1u;
}

int  main_020572cc_usa_call(u32 *a1, int a2)
{
  u8 v4[16];

  OS_SPrintf(v4, 0x20c43f4u, a2);
  return ghiAppendDataToBuffer(a1, (int)v4, 0);
}

int  main_02057304_usa_body(int result)
{
  *(u32 *)(result + 12) = 0;
  *(u32 *)(result + 16) = 0;
  if ( *(u32 *)(result + 32) == 0 )
  {
    result = *(u32 *)(result + 4);
    *(u8 *)result = 0;
  }
  return result;
}

int  main_0205750c_usa_call(u32 *a1)
{
  int result;
  int v3;

  result = a1[93];
  if ( result != 0 )
  {
    v3 = ArrayLength(a1[89]);
    return ((int ( *)(u32, u32, u32, u32, int, u32))a1[93])(
             a1[1],
             a1[91],
             a1[92],
             a1[90],
             v3,
             a1[18]);
  }
  return result;
}

void main_0205755c_usa_call(void)
{
}

void main_02057560_usa_call(void)
{
}

void main_02057564_usa_call(void)
{
}

void main_02057568_usa_call(void)
{
}

u32 main_02058da4_usa(void)
{
    return 1u;
}

int  main_0205a244_usa_call(int a1, int a2, int a3, int a4, int a5)
{
  return ghttpPostExA(a1, 0, a2, 0, a3, 0, a4, a5);
}

int  main_0205a460_usa_call(int result)
{
  if ( result != 0 )
    return target_0205a610();
  return result;
}

int  main_0205a474_usa_call(int result)
{
  if ( result != 0 )
    return target_0205a620(result);
  return result;
}

void main_0205a610_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x18u) = arg1;
}

u32 main_0205a618_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x18u);
    return v0;
}

int  main_0205a620_usa_call(u32 **a1)
{
  ArrayFree(*a1);
  return gsifree((int)a1);
}

int  main_0205a718_usa_call(int a1, int a2)
{
  u32 v4[6];

  v4[2] = a2;
  v4[0] = 3;
  ArrayAppend(*(u32 **)a1, (int)v4);
  *(u32 *)(a1 + 16) = 1;
  if ( *(u32 *)(a1 + 12) == 1 )
    *(u32 *)(a1 + 20) = 1;
  return 1;
}

int  main_0205ab64_usa_call(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 352);
  if ( v1 == 0 )
    return 0;
  if ( *(u32 *)(v1 + 12) != 0 )
    return ghiPostGetHasFilesContentLength(a1);
  return ghiPostGetNoFilesContentLength(a1);
}
