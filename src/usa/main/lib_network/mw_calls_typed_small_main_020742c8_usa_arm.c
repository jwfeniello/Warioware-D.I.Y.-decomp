/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrayNth target_0204f808
#define Strlen_020ab40c target_020ab40c
#define ArrayLength target_0204f800
#define ArrayFree target_0204f7b8
#define ArrayDeleteAt target_0204f97c
#define MemCopyBytes target_020a8c44
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ArrayFree();
extern int ArrayLength();
extern int ArrayNth();
extern int ArrayDeleteAt();
extern int target_020742ac();
extern int target_020743d8();
extern int target_020744c4();
extern int target_0207458c();
extern int target_02074e18();
extern int target_02075550();
extern int target_020765c0();
extern int target_02076c90();
extern int target_02076d98();
extern int target_02076e20();
extern int target_02077420();
extern int MemCopyBytes();
extern int Strlen_020ab40c();
extern int strncmp();

int  main_020742c8_usa_call(int a1)
{
  target_020742ac(a1);
  return target_020744c4(a1 + 76);
}

u32 main_02074324_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x6f0u);
    return v0;
}

int  main_0207440c_usa_call(int a1, int a2)
{
  int *v4;
  int v5;

  v4 = (int *)ArrayNth(*(int **)(a1 + 4), a2);
  v5 = *v4;
  (*(void ( **)(int, int, int, u32))(a1 + 1160))(a1, 2, *v4, *(u32 *)(a1 + 1172));
  ArrayDeleteAt(*(int **)(a1 + 4), a2);
  return target_020743d8(a1, v5);
}

int  main_02074458_usa_call(int a1, int a2)
{
  return *(u32 *)ArrayNth(*(int **)(a1 + 4), a2);
}

int  main_02074610_usa_call(int a1)
{
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;
  int v7;

  v2 = *(u32 *)(a1 + 128);
  if ( v2 > 0 )
  {
    v3 = (int)*(u32 *)0x20c6fecu;
    if ( v2 > (unsigned int)Strlen_020ab40c(*(u32 *)0x20c6fecu) )
    {
      v4 = *(u32 *)(a1 + 124);
      v5 = (int)*(u32 *)0x20c6fecu;
      v6 = Strlen_020ab40c(*(u32 *)0x20c6fecu);
      if ( strncmp(v4, v5, v6) == 0 )
      {
        v7 = Strlen_020ab40c(v3);
        target_02075550(a1, v4 + v7);
        (*(void ( **)(int, int, u32, u32))(a1 + 1160))(
          a1,
          5,
          *(u32 *)0x21cd8b8u,
          *(u32 *)(a1 + 1172));
      }
    }
  }
  (*(void ( **)(int, int, u32, u32))(a1 + 1160))(
    a1,
    4,
    *(u32 *)0x21cd8b8u,
    *(u32 *)(a1 + 1172));
  return target_02074e18(a1);
}

void main_020748a0_usa(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u32 *)arg0;
    *(volatile u8 *)v0 = arg1;
    u32 v2 = *(volatile u32 *)arg2;
    *(volatile u32 *)arg2 = (v2 + 1u);
    u32 v4 = *(volatile u32 *)arg0;
    *(volatile u32 *)arg0 = (v4 + 1u);
}

int  main_02074970_usa_call(u32 *a1, int a2, int a3, u32 *a4)
{
  int result;

  MemCopyBytes(*a1, a2, a3);
  *a4 += a3;
  result = *a1 + a3;
  *a1 = result;
  return result;
}

int  main_02074db4_usa_call(int a1)
{
  int result;
  int v3;
  int *v4;

  result = *(u32 *)(a1 + 8);
  if ( result != 0 )
  {
    v3 = 0;
    if ( ArrayLength(result) > 0 )
    {
      do
      {
        v4 = (int *)ArrayNth(*(int **)(a1 + 8), v3);
        target_0207458c(a1, *v4);
        ++v3;
      }
      while ( v3 < ArrayLength(*(u32 *)(a1 + 8)) );
    }
    ArrayFree(*(u32 **)(a1 + 8));
    *(u32 *)(a1 + 8) = 0;
    return 0;
  }
  return result;
}

void main_02075550_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x6b0u) = arg1;
}

u32 main_020765b8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x48u);
    return v0;
}

int  main_02076614_usa_call(int a1, int a2, int a3, int a4)
{
  return target_020765c0(a1, a2, a3, a4, 0, 0x20772ecu);
}

int  main_0207663c_usa_call(int a1, int a2, int a3, int a4)
{
  return target_020765c0(a1, a2, a3, a4, 1, 0x2077398u);
}

int  main_02076664_usa_call(int a1, int a2, int a3, int a4)
{
  return target_020765c0(a1, a2, a3, a4, 2, 0x207740cu);
}

int  main_0207668c_usa_call(int a1, int a2, int a3, int a4)
{
  return target_020765c0(a1, a2, a3, a4, 3, 0x2077d98u);
}

int  main_020766b4_usa_call(int a1, int a2, int a3, int a4)
{
  return target_020765c0(a1, a2, a3, a4, 4, 0x2077e70u);
}

int  main_020766dc_usa_call(int a1, int a2, int a3, int a4)
{
  return target_020765c0(a1, a2, a3, a4, 5, 0x2077f78u);
}

int  main_020767d8_usa_body(int result)
{
  if ( result >= 7 )
    return 7;
  return result;
}

int  main_02076df8_usa_call(int *a1, int a2)
{
  int result;

  a1[8] = a2;
  result = target_02076c90(a1);
  if ( result == 0 )
  {
    target_02076d98(a1);
    return 0;
  }
  return result;
}

int  main_02077300_usa_call(int a1)
{
  u32 *v1;
  int v3;
  int v4;

  v1 = *(u32 **)(a1 + 8);
  if ( *v1 == 0 )
    return 4;
  v3 = v1[3];
  if ( v3 <= 0 )
    return 6;
  v4 = v1[2];
  if ( v4 != 0 )
    return target_02076e20(v4, v3);
  else
    return 5;
}

int  main_020773ac_usa_body(int a1)
{
  if ( **(u32 **)(a1 + 8) != 0 )
    return 0;
  else
    return 4;
}

int  main_02077be4_usa_call(int a1)
{
  u32 *v1;
  int v3;
  int v4;

  v1 = *(u32 **)(a1 + 8);
  if ( *v1 == 0 )
    return 4;
  v3 = v1[2];
  if ( v3 <= 0 )
    return 6;
  v4 = v1[1];
  if ( v4 == 0 )
    return 5;
  if ( (int)v1[5] < 0 )
    return 10;
  if ( (int)v1[6] > 0 )
    return target_02077420(v4, v3);
  return 11;
}

int  main_02077dac_usa_call(int a1)
{
  u32 *v1;
  int v3;
  int v4;

  v1 = *(u32 **)(a1 + 8);
  if ( *v1 == 0 )
    return 4;
  v3 = v1[2];
  if ( v3 <= 0 )
    return 6;
  v4 = v1[1];
  if ( v4 != 0 )
    return target_02077420(v4, v3);
  else
    return 5;
}

int  main_02077e84_usa_call(int a1)
{
  u32 *v1;
  int v3;
  int v4;

  v1 = *(u32 **)(a1 + 8);
  if ( *v1 == 0 )
    return 4;
  if ( (int)v1[2] <= 0 )
    return 13;
  if ( v1[1] == 0 )
    return 12;
  v3 = v1[4];
  if ( v3 <= 0 )
    return 6;
  v4 = v1[3];
  if ( v4 != 0 )
    return target_02077420(v4, v3);
  else
    return 5;
}

int  main_02077f8c_usa_call(int a1)
{
  u32 *v1;
  int v3;
  int v4;

  v1 = *(u32 **)(a1 + 8);
  if ( *v1 == 0 )
    return 4;
  v3 = v1[2];
  if ( v3 <= 0 )
    return 6;
  v4 = v1[1];
  if ( v4 != 0 )
    return target_02077420(v4, v3);
  else
    return 5;
}
