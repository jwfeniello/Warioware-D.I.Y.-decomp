/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SBlGet ov030_0223bb38_usa
#define DWCi_SBlGetState ov030_0223bb4c_usa
#define DWCi_SBlEnable ov030_0223bb6c_usa
#define DWCi_SBlDisable ov030_0223bb84_usa
#define DWCi_SETTINGlGetIp ov030_0223c898_usa_call
#define DWCi_SETTINGlGetNetMask ov030_0223c8d8_usa_call
#define DWCi_SETTINGlGetSetType ov030_0223c9e4_usa
#define DWCi_SETTINGlGetMemMap ov030_0223cddc_usa
#define DWCi_SETTINGlErasePage ov030_0223cdec_usa_call
#define DWCi_USBAPlSetCallback ov030_0223e04c_usa_body
#define OS_SPrintf target_02092cbc
#define DC_FlushRange target_02093e28
#define DWCi_ChangeScene target_0222de28
#define DWCi_TSKlForm target_02244b80
#define DWCi_TSKlDelete target_02244c28
#define LoadSubBg1ScreenData target_02091ba4
#define LoadBgScreenDataD target_02091c04
#define CopyHalfwords target_020954f0
#define MemCopy32 target_020955c4
#define MI_CpuFill8 target_0209561c
#define MemCopyAsm target_020956d8
#define setting_write target_0223ced8
#define DWCi_ARClRelease target_02242078
#define DWCi_CELLlSetPosition target_02242540
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LoadSubBg1ScreenData();
extern int LoadBgScreenDataD();
extern int OS_SPrintf();
extern int DC_FlushRange();
extern int CopyHalfwords();
extern int MemCopy32();
extern int MI_CpuFill8();
extern int MemCopyAsm();
extern int DWCi_ChangeScene();
extern int setting_write();
extern int target_0223d1e0();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int DWCi_ARClRelease();
extern int DWCi_CELLlSetPosition();
extern int target_022438b4();
extern int DWCi_TSKlForm();
extern int DWCi_TSKlDelete();

int  ov030_0223b700_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return DWCi_ChangeScene((int)0x223b72cu);
  }
  return result;
}

int  ov030_0223b72c_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x223b494u);
  return result;
}

int  ov030_0223b810_usa_call(int a1)
{
  int v2;
  int result;

  v2 = target_022438b4(0x608u, 4);
  *(u32 *)0x2255794u = v2;
  MemCopy32(a1, v2 + 4, 1536);
  result = DWCi_TSKlForm(1, 0x223b90cu, 0, 120);
  **(u32 **)0x2255794u = result;
  return result;
}

u32 ov030_0223b89c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255794u;
    *(volatile u8 *)(v0 + 0x604u) = 1u;
    return v0;
}

int  ov030_0223b8b4_usa_call(int a1, int a2, int a3, int a4)
{
  int result;
  int v7;
  int v8;
  int v9;

  result = *(u32 *)0x2255794u + 4;
  v7 = result + 2 * a2;
  v8 = 0;
  if ( a4 > 0 )
  {
    v9 = 2 * a3;
    do
    {
      result = CopyHalfwords(a1, v7, v9);
      ++v8;
      a1 += 64;
      v7 += 64;
    }
    while ( v8 < a4 );
  }
  return result;
}

int ov030_0223b90c_usa_call()
{
  int result;

  result = *(unsigned char *)(*(u32 *)0x2255794u + 1540);
  if ( *(u8 *)(*(u32 *)0x2255794u + 1540) != 0 )
  {
    DC_FlushRange(*(u32 *)0x2255794u + 4, 1536);
    LoadBgScreenDataD(*(u32 *)0x2255794u + 4, 0, 1536);
    result = *(u32 *)0x2255794u;
    *(u8 *)(*(u32 *)0x2255794u + 1540) = 0;
  }
  return result;
}

u32 DWCi_SBlGet(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x1au);
    return v1;
}

u32 DWCi_SBlGetState(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x1du);
    return v1;
}

u32 DWCi_SBlEnable(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    *(volatile u8 *)(v0 + 0x1eu) = 0u;
    return v0;
}

u32 DWCi_SBlDisable(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    *(volatile u8 *)(v0 + 0x1eu) = 1u;
    return v0;
}

int  ov030_0223c0ac_usa_call(int a1)
{
  char v1;
  int result;

  v1 = a1;
  DWCi_CELLlSetPosition(
    *(u32 *)*(u32 *)0x22557a0u,
    -1,
    *(unsigned short *)(*(u32 *)0x22557a0u + 16),
    a1 + *(unsigned short *)(*(u32 *)0x22557a0u + 18));
  result = *(u32 *)0x22557a0u;
  *(u8 *)(*(u32 *)0x22557a0u + 26) = v1;
  return result;
}

int ov030_0223c0e8_usa_call()
{
  int result;

  result = *(u32 *)0x22557a4u;
  if ( *(u32 *)0x22557a4u == 0 )
  {
    result = target_022438b4(0x1e60u, 32);
    *(u32 *)0x22557a4u = result;
  }
  return result;
}

u32 ov030_0223c5d8_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    return (v0 + 0x400u);
}

void ov030_0223c5ec_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    *(volatile u8 *)(v0 + 0x4f5u) = arg0;
}

void ov030_0223c600_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    *(volatile u8 *)(v0 + 0x4f6u) = arg0;
}

int  ov030_0223c614_usa_call(int a1)
{
  int result;

  MemCopyAsm(a1, *(u32 *)0x22557a8u + 1088, 32);
  result = *(u32 *)0x22557a8u;
  *(u8 *)(*(u32 *)0x22557a8u + 1255) = 0;
  return result;
}

int  DWCi_SETTINGlGetIp(int a1)
{
  return OS_SPrintf(
           a1,
           0x2251738u,
           *(unsigned char *)(*(u32 *)0x22557a8u + 1216),
           *(unsigned char *)(*(u32 *)0x22557a8u + 1217),
           *(unsigned char *)(*(u32 *)0x22557a8u + 1218),
           *(unsigned char *)(*(u32 *)0x22557a8u + 1219));
}

int  DWCi_SETTINGlGetNetMask(int a1)
{
  return OS_SPrintf(
           a1,
           0x2251738u,
           *(unsigned char *)(*(u32 *)0x22557a8u + 1264),
           *(unsigned char *)(*(u32 *)0x22557a8u + 1265),
           *(unsigned char *)(*(u32 *)0x22557a8u + 1266),
           *(unsigned char *)(*(u32 *)0x22557a8u + 1267));
}

u32 DWCi_SETTINGlGetSetType(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    u32 v1 = *(volatile u8 *)((v0 + (arg0 << 8)) + 0xe7u);
    return v1;
}

u32 DWCi_SETTINGlGetMemMap(void)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    return v0;
}

int  DWCi_SETTINGlErasePage(int a1)
{
  int v2;

  v2 = *(u32 *)0x22557a8u + (a1 << 8);
  MI_CpuFill8(v2, 0, 239);
  *(u8 *)(v2 + 231) = -1;
  return setting_write(a1);
}

int  ov030_0223dd64_usa_call(int a1)
{
  DC_FlushRange(*(u32 *)0x22557b0u, 1536);
  LoadSubBg1ScreenData(*(u32 *)0x22557b0u, 0, 1536);
  DWCi_ARClRelease(*(u32 *)0x22557b0u);
  return DWCi_TSKlDelete(1, a1);
}

void DWCi_USBAPlSetCallback(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557b8u;
    *(volatile u32 *)((v0 + 0x1000u) + 0x370u) = arg0;
}

int ov030_0223e7c0_usa_call()
{
  int result;

  DWCi_TSKlDelete(0, *(u32 *)(*(u32 *)0x22557bcu + 20));
  result = DWCi_TSKlForm(1, 0x223ee24u, 0, 120);
  *(u32 *)(*(u32 *)0x22557bcu + 20) = result;
  return result;
}
