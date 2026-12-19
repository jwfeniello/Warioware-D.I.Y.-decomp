/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Acc_GetPlayerId ov030_02244d88_usa_call
#define DWC_SetGsProfileId ov030_02245758_usa_call
#define MI_CpuFill8 target_0209561c
#define DWC_ReportFriendData target_02245888
#define AddHeaderList target_02245a7c
#define WakeThreadIfNotDone target_020933e0
#define ClearQuad_02093bcc target_02093bcc
#define MATHi_CRC32InitTableRev target_020a62bc
#define ComputeCrc32 target_020a6388
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int WakeThreadIfNotDone();
extern int ClearQuad_02093bcc();
extern int MI_CpuFill8();
extern int MATHi_CRC32InitTableRev();
extern int ComputeCrc32();
extern int target_02244d3c();
extern int target_02244ddc();
extern int target_02244de4();
extern int target_02244dec();
extern int target_02244ee8();
extern int target_02244f00();
extern int DWC_ReportFriendData();
extern int AddHeaderList();
extern int target_02245c0c();
extern int target_02246050();
extern int target_02246440();
extern int target_02247158();
extern int target_02247280();

u32 DWCi_Acc_GetPlayerId(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 8u);
    return v0;
}

u32 ov030_02244da4_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    return v0;
}

int  ov030_02244dac_usa_call(int *a1, int a2, int a3)
{
  int result;

  result = target_02244d3c(a1, a3, 0, 0x7ffu);
  a1[1] = a2;
  return result;
}

void ov030_02244dd4_usa_call(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 8u) = arg1;
}

int  ov030_02244ddc_usa_call(int result, int a2, int a3)
{
  *(u32 *)(result + 4) = a2;
  *(u32 *)(result + 8) = a3;
  return result;
}

void ov030_02244de4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 4u) = arg1;
}

u32 ov030_02244dec_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return (0x1fffffu & (v0 >> 11));
}

int  ov030_02244e00_usa_call(u32 *a1)
{
  return target_02244dec(a1) & 3;
}

int  ov030_02244f00_usa_call(int *a1, int a2)
{
  int v4;

  v4 = target_02244dec(a1);
  return target_02244ee8(a1, v4 & 0xFFFFFFFC | a2);
}

int  ov030_02244f50_usa_call(int *a1)
{
  int v2;

  v2 = target_02244dec(a1);
  return target_02244ee8(a1, v2 & 0xFFFFFFC3);
}

int  ov030_02244f70_usa_call(int *a1, int a2)
{
  int v3;

  if ( a2 != 0 )
    v3 = target_02244dec(a1) | 8;
  else
    v3 = target_02244dec(a1) & 0xFFFFFFF7;
  return target_02244ee8(a1, v3);
}

int  ov030_02244fa0_usa_call(int *a1, int a2)
{
  int v3;

  if ( a2 != 0 )
    v3 = target_02244dec(a1) | 0x10;
  else
    v3 = target_02244dec(a1) & 0xFFFFFFEF;
  return target_02244ee8(a1, v3);
}

int  ov030_02244fd0_usa_call(int *a1, int a2)
{
  int v3;

  if ( a2 != 0 )
    v3 = target_02244dec(a1) | 0x20;
  else
    v3 = target_02244dec(a1) & 0xFFFFFFDF;
  return target_02244ee8(a1, v3);
}

int  ov030_022455c8_usa_call(int a1)
{
  int v2;
  int result;
  u8 v4[1024];

  v2 = 0xedb88320u;
  *(u32 *)(a1 + 32) &= ~1u;
  MATHi_CRC32InitTableRev(v4, v2);
  result = ComputeCrc32(v4, a1, 60);
  *(u32 *)(a1 + 60) = result;
  return result;
}

int  ov030_022456c8_usa_call(int *a1, int a2, int a3)
{
  MI_CpuFill8(a1, 0, 12);
  target_02244ddc((int)a1, a2, a3);
  return target_02244f00(a1, 2);
}

int  DWC_SetGsProfileId(int *a1, int a2)
{
  MI_CpuFill8(a1, 0, 12);
  target_02244de4((int)a1, a2);
  return target_02244f00(a1, 3);
}

int  ov030_02245910_usa_call(int a1)
{
  DWC_ReportFriendData(a1, (u32 *)(a1 + 4));
  return DWC_ReportFriendData(a1, (u32 *)(a1 + 16));
}

int  ov030_02245cac_usa_call(int a1, int a2, int a3)
{
  if ( *(u32 *)a1 != 0 )
    return 0;
  else
    return AddHeaderList((u32 **)(a1 + 52), a2, a3, 24);
}

int  ov030_02245cd0_usa_call(int a1, int a2, int a3)
{
  int v6;
  int v8;

  v6 = 0;
  if ( *(u32 *)a1 != 0 )
    return 0;
  v8 = target_02247280(a3);
  if ( target_02245c0c(a1, a3, v8) != 0 )
  {
    v6 = AddHeaderList((u32 **)(a1 + 56), a2, a3, 24);
    if ( v6 != 0 )
      *(u32 *)(**(u32 **)(a1 + 56) + 16) = v8;
  }
  return v6;
}

int  ov030_02245d44_usa_body(u32 *a1, int a2, int a3)
{
  if ( *a1 != 0 )
    return 0;
  a1[7] = a2;
  a1[6] = a3;
  return 1;
}

int ov030_02245f50_usa_call()
{
  ClearQuad_02093bcc(0x2256134u);
  return 1;
}

void ov030_02245f68_usa_call(void)
{
}

int ov030_0224600c_usa_call()
{
  *(u32 *)0x2255860u = 1;
  target_02246050();
  return WakeThreadIfNotDone(0x225616cu);
}

int  ov030_0224647c_usa_call(int a1, int a2, unsigned int a3, signed int a4, int a5)
{
  int v6;
  signed int v11;

  v6 = *(u32 *)(a1 + 48);
  if ( target_02246440(v6, a3) )
    return 0xfffffc15u;
  v11 = *(u32 *)(v6 + 12) - a3;
  if ( a4 <= v11 )
    v11 = a4;
  return target_02247158(a1, a2, *(u32 *)(v6 + 24) + a3, v11, a5);
}
