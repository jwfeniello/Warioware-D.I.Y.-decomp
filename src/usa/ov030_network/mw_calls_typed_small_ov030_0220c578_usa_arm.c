/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_GetNintendoShopWepKey ov030_0220ed10_usa_call
#define DWCi_AC_GetPostalCode ov030_0220ed38_usa_call
#define makeShopWepKey ov030_0220eebc_usa_call
#define WDS_GetWorkAreaSize ov030_0220f58c_usa_body
#define DWCi_AC_GetMemPtr target_0220c9b8
#define MemCopyAsm target_020956d8
#define decodeSSID target_0220edb8
#define SOC_Startup target_0207aabc
#define Copy32 target_02095540
#define DGT_Hash1Reset target_0209986c
#define MATH_MD5Update target_020998ac
#define DGT_Hash1GetDigest_R target_02099974
#define memcmp target_020a8d1c
#define GetBeacon target_0220cc54
#define DWCi_AC_CloseNetwork target_0220d794
#define GetProgramaError target_0220d968
#define MakeSOCConfig target_0220eae8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SOC_Startup();
extern int Copy32();
extern int MemCopyAsm();
extern int DGT_Hash1Reset();
extern int MATH_MD5Update();
extern int DGT_Hash1GetDigest_R();
extern int memcmp();
extern int DWCi_AC_GetMemPtr();
extern int target_0220ca70();
extern int target_0220ca8c();
extern int target_0220cab0();
extern int target_0220cac4();
extern int GetBeacon();
extern int DWCi_AC_CloseNetwork();
extern int target_0220d918();
extern int GetProgramaError();
extern int target_0220d9ac();
extern int target_0220d9b4();
extern int target_0220d9d0();
extern int MakeSOCConfig();
extern int decodeSSID();
extern int target_0220eebc();
extern int target_02212560();

int ov030_0220c578_usa_call()
{
  unsigned int v0;

  v0 = target_0220ca70();
  if ( v0 <= 1 )
    return 0;
  if ( v0 < 7 )
    return 1;
  if ( v0 == 9 )
    return 4;
  if ( v0 < 0xA )
    return 2;
  if ( v0 == 11 )
    return 4;
  if ( v0 < 0x10 )
    return 3;
  if ( v0 == 16 )
    return 5;
  if ( v0 == 17 )
    return 4;
  return target_0220d918();
}

int  ov030_0220c7c4_usa_call(int a1, int a2)
{
  int v4;

  v4 = DWCi_AC_GetMemPtr(16);
  return Copy32(a2, v4 + (a1 << 8), 240);
}

int  ov030_0220c7f0_usa_call(int a1, int a2)
{
  int v4;
  int v5;

  v4 = DWCi_AC_GetMemPtr(1);
  v5 = *(unsigned char *)(v4 + 8);
  if ( (v5 & a1) != 0 )
    return 0;
  *(u8 *)(v4 + 8) = v5 | a1;
  return (*(int ( **)(int, int))v4)(a1, a2);
}

int  ov030_0220ca8c_usa_call(int a1)
{
  int v2;
  int result;

  v2 = DWCi_AC_GetMemPtr(1);
  *(u32 *)(v2 + 12) = a1;
  result = target_0220ca70();
  *(u8 *)(v2 + 10) = result;
  return result;
}

unsigned int  ov030_0220cb6c_usa_body(unsigned int result)
{
  if ( result > 2 )
    return (unsigned char)(result - 3);
  return result;
}

int  ov030_0220d1d0_usa_call(short *a1)
{
  int result;
  int v3;
  int v4;

  result = DWCi_AC_GetMemPtr(16);
  v3 = *a1;
  if ( v3 == 5 )
  {
    if ( a1[1] != 0 )
    {
      v4 = *((u32 *)a1 + 2);
      switch ( v4 )
      {
        case 13:
          *(u8 *)(result + 3348) = 1;
          break;
        case 15:
          *(u8 *)(result + 3348) = 2;
          break;
        case 17:
          *(u8 *)(result + 3348) = 3;
          break;
        default:
          *(u8 *)(result + 3348) = 4;
          break;
      }
    }
  }
  else if ( v3 == 7 )
  {
    return GetBeacon(*((u32 *)a1 + 1));
  }
  return result;
}

int  ov030_0220d68c_usa_body(int a1)
{
  if ( (unsigned int)(*(unsigned char *)(a1 + 3339) << 28) >> 30 == 1 )
    return 786432;
  else
    return 0x80000;
}

int ov030_0220d8f4_usa_call()
{
  int v0;

  v0 = DWCi_AC_GetMemPtr(1);
  if ( DWCi_AC_CloseNetwork((u8 *)(v0 + 10)) == 1 )
    return 18;
  else
    return 17;
}

int ov030_0220d918_usa_call()
{
  int v0;
  int v1;

  v0 = DWCi_AC_GetMemPtr(1);
  v1 = target_0220cab0();
  if ( v1 < 4 )
    return GetProgramaError();
  if ( v1 < 5 )
    return target_0220d9ac();
  if ( v1 == 5 )
    return target_0220d9b4(v0);
  return target_0220d9d0(v0);
}

u32 ov030_0220d9ac_usa(void)
{
    return (~5u);
}

int  ov030_0220e918_usa_call(int a1)
{
  int v2;
  int v3;

  v2 = DWCi_AC_GetMemPtr(1);
  v3 = DWCi_AC_GetMemPtr(4);
  MakeSOCConfig(v2, a1, v3);
  *(u32 *)0x21cd944u = 4;
  if ( SOC_Startup(v3) == 0 )
    return 12;
  target_0220ca8c(2);
  return 17;
}

int ov030_0220ea0c_usa_call()
{
  int v0;

  v0 = DWCi_AC_GetMemPtr(8);
  if ( target_02212560(v0) == 0 )
    return 14;
  target_0220ca8c(3);
  return 17;
}

int  ov030_0220eaa4_usa_call(int a1)
{
  target_0220cac4(*(unsigned char *)(a1 + 3341));
  return 16;
}

int  DWCi_AC_GetNintendoShopWepKey(int a1, int a2)
{
  u8 v4[24];

  decodeSSID(a1, v4);
  return target_0220eebc(v4, a2);
}

int  DWCi_AC_GetPostalCode(int a1, int a2)
{
  int result;
  u8 v4[8];
  u8 v5[16];

  decodeSSID(a1, v4);
  result = memcmp(v4, 0x224f240u, 8);
  if ( result == 0 )
    return MemCopyAsm(v5, a2, 10);
  return result;
}

int  makeShopWepKey(int a1, int a2)
{
  u8 v5[3];
  u8 v6[17];
  u8 v7[88];

  DGT_Hash1Reset(v7);
  MATH_MD5Update(v7, a1, 24);
  DGT_Hash1GetDigest_R(v5, v7);
  return MemCopyAsm(v6, a2, 13);
}

u32 WDS_GetWorkAreaSize(void)
{
    return 0x1da0u;
}

int  ov030_0220fcd0_usa_body(int a1)
{
  int i;
  unsigned int v2;

  for ( i = 0; i < 10; ++i )
  {
    v2 = *(unsigned char *)(a1 + i);
    if ( v2 < 0x20 || v2 > 0x7E )
      return 0;
  }
  return 1;
}

void ov030_0220fd68_usa(u32 arg0)
{
    *(volatile u32 *)0x224f258u = arg0;
}

u32 ov030_0220fd78_usa(void)
{
    u32 v0 = *(volatile u32 *)0x224f258u;
    return v0;
}
