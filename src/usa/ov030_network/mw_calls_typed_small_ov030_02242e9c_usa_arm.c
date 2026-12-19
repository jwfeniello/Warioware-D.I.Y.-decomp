/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_FNTlDelete ov030_02242e9c_usa_call
#define DWCUtilText_UploadTask ov030_02243040_usa_call
#define DWCi_FNTlDeleteBg ov030_022430c8_usa_call
#define DWCi_FNTlDrawCharEx ov030_02243200_usa_call
#define DWCi_IPTlEnd ov030_022439d4_usa_call
#define DWCi_IPTlRead ov030_02243a0c_usa_call
#define DWCi_TSKlChangeFunc ov030_02244c20_usa
#define MemFill32 target_02095568
#define EnableIrqMask target_0209281c
#define DisableIrqMask target_0209284c
#define DC_FlushRange target_02093e28
#define NNS_FndFreeToExpHeap target_02087ef8
#define G2_GetBG0CharPtr target_020911d4
#define Fill16 target_020954c8
#define MI_CpuFill8 target_0209561c
#define NNS_FndCreateExpHeapEx target_02087e84
#define NNS_G2dCharCanvasDrawChar target_0208af74
#define NNS_G2dArrangeOBJ1D target_0208b2b4
#define GX_SetBankForLCDC target_020909b8
#define GX_DisableBankForLCDC target_02090e70
#define GX_LoadOAM target_02091988
#define GXS_LoadOAM target_020919dc
#define LoadBgCharDataA target_02091cc4
#define LoadSubBg0CharData target_02091d24
#define HaltForever target_02094ec0
#define TP_RequestAutoSamplingStopAsync target_0209ac90
#define TP_WaitBusy target_0209b048
#define TP_CheckError target_0209b060
#define DWCi_CELLlGetObj target_02242408
#define DWCi_CELLlSetEffect target_0224241c
#define DWCi_CELLlSetPalette target_022424c0
#define ReadMenuKeys target_02243a1c
#define input_readTouch target_02243b20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int NNS_FndCreateExpHeapEx();
extern int NNS_FndFreeToExpHeap();
extern int NNS_G2dCharCanvasDrawChar();
extern int NNS_G2dArrangeOBJ1D();
extern int GX_SetBankForLCDC();
extern int GX_DisableBankForLCDC();
extern int G2_GetBG0CharPtr();
extern int GX_LoadOAM();
extern int GXS_LoadOAM();
extern int LoadBgCharDataA();
extern int LoadSubBg0CharData();
extern int EnableIrqMask();
extern int DisableIrqMask();
extern int DC_FlushRange();
extern int HaltForever();
extern int Fill16();
extern int MemFill32();
extern int MI_CpuFill8();
extern int TP_RequestAutoSamplingStopAsync();
extern int TP_WaitBusy();
extern int TP_CheckError();
extern int DWCi_CELLlGetObj();
extern int DWCi_CELLlSetEffect();
extern int DWCi_CELLlSetPalette();
extern int target_02242630();
extern int target_022428b0();
extern int target_02243868();
extern int target_022438d8();
extern int ReadMenuKeys();
extern int input_readTouch();
extern int target_02244208();
extern int target_0224465c();
extern int target_02244c48();

int  DWCi_FNTlDelete(int a1)
{
  target_0224465c(*(u32 *)(a1 + 40));
  return target_022428b0(*(unsigned short **)(*(u32 *)0x22557e4u + 1648), a1);
}

int  DWCUtilText_UploadTask(int a1, u8 *a2)
{
  int result;
  int v4;

  result = (unsigned char)*a2;
  if ( *a2 != 0 )
  {
    v4 = *(u32 *)0x22557e4u;
    if ( a2 == (u8 *)(*(u32 *)0x22557e4u + 1660) )
    {
      DC_FlushRange(*(u32 *)(v4 + 1592), 24576);
      LoadBgCharDataA(*(u32 *)(*(u32 *)0x22557e4u + 1592), 0, 24576);
    }
    else
    {
      DC_FlushRange(*(u32 *)(v4 + 1640), 12288);
      LoadSubBg0CharData(*(u32 *)(*(u32 *)0x22557e4u + 1640), 12288, 12288);
    }
    *a2 = 0;
    return 0;
  }
  return result;
}

int  DWCi_FNTlDeleteBg(int a1)
{
  int v2;
  int v3;

  target_02244c48(1, *(u32 *)(a1 + 44));
  if ( a1 == *(u32 *)0x22557e4u + 1552 )
  {
    v2 = G2_GetBG0CharPtr();
    Fill16(0, v2, 24576);
  }
  else
  {
    v3 = G2_GetBG0CharPtr();
    Fill16(0, v3, 12288);
  }
  return target_022438d8(a1 + 40);
}

int  DWCi_FNTlDrawCharEx(int a1, int a2, int a3, int a4, unsigned short a5, int a6)
{
  return NNS_G2dCharCanvasDrawChar(a1, *(u32 *)0x22557e4u + 8 * a6, a2, a3, a4, a5);
}

int  ov030_022433bc_usa_call(int a1, int a2, int a3, int a4, int a5)
{
  int v9;

  v9 = DWCi_CELLlGetObj(a4, 0);
  DWCi_CELLlSetEffect(a4, -1, 0, 0);
  DWCi_CELLlSetPalette(a4, -1, 0, 15);
  target_02242630(a4, -1, a5);
  return NNS_G2dArrangeOBJ1D(
           v9,
           *(unsigned char *)(a1 + 46),
           *(unsigned char *)(a1 + 47),
           a2,
           a3,
           0,
           *(unsigned short *)(a1 + 44),
           2);
}

void ov030_02243478_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)arg2 = arg0;
    *(volatile u16 *)(arg2 + 2u) = arg1;
}

short  ov030_02243484_usa_body(short result, short a2, short a3, short a4, u16 *a5)
{
  *a5 = result;
  a5[1] = a2;
  a5[2] = a3;
  a5[3] = a4;
  return result;
}

int  ov030_0224349c_usa_body(u16 *a1, u16 *a2, u16 *a3)
{
  int result;

  *a3 = *a1;
  a3[1] = a1[1];
  a3[2] = *a1 + *a2;
  result = (unsigned short)a1[1] + (unsigned short)a2[1];
  a3[3] = result;
  return result;
}

int  ov030_02243804_usa_call(int a1)
{
  int result;

  MI_CpuFill8(a1, 0, 0x40000);
  result = NNS_FndCreateExpHeapEx(a1, 0x40000, 0);
  *(u32 *)0x22557e8u = result;
  if ( result == 0 )
    return HaltForever();
  return result;
}

int  ov030_022438b4_usa_call(int a1, int a2)
{
  int v3;
  int v4;
  int v5;

  v3 = target_02243868(a1, a2);
  v4 = a1;
  v5 = v3;
  MI_CpuFill8(v3, 0, v4);
  return v5;
}

int  ov030_022438d8_usa_call(u32 *a1)
{
  int result;
  int v3;

  result = DisableIrqMask(1);
  v3 = result;
  if ( *a1 != 0 )
  {
    NNS_FndFreeToExpHeap(*(u32 *)0x22557e8u);
    EnableIrqMask(v3);
    *a1 = 0;
    return 0;
  }
  return result;
}

int  ov030_0224391c_usa_call(int a1)
{
  int result;
  int v3;

  result = DisableIrqMask(1);
  v3 = result;
  if ( a1 != 0 )
  {
    NNS_FndFreeToExpHeap(*(u32 *)0x22557e8u, a1);
    return EnableIrqMask(v3);
  }
  return result;
}

int DWCi_IPTlEnd()
{
  do
  {
    TP_RequestAutoSamplingStopAsync();
    TP_WaitBusy(4);
  }
  while ( TP_CheckError(4) != 0 );
  return target_022438d8(0x22557f0u);
}

int DWCi_IPTlRead()
{
  int v0;

  v0 = ReadMenuKeys();
  return input_readTouch(v0);
}

int  ov030_02244208_usa_call(u32 *a1)
{
  int v2;

  v2 = DisableIrqMask(1);
  *(u32 *)(*a1 + 4) = a1[1];
  *(u32 *)a1[1] = *a1;
  a1[1] = 0;
  *a1 = 0;
  return EnableIrqMask(v2);
}

int ov030_0224432c_usa_call()
{
  DC_FlushRange(*(u32 *)0x225580cu, 2048);
  GX_LoadOAM(*(u32 *)0x225580cu, 0, 1024);
  return GXS_LoadOAM(*(u32 *)0x225580cu + 1024, 0, 1024);
}

u32 ov030_0224440c_usa_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x225580cu;
    return ((v0 + (arg0 << 10)) + (arg1 << 3));
}

int  ov030_0224469c_usa_body(int a1, int a2)
{
  int i;

  for ( i = 0; i < a2; ++i )
  {
    if ( *(u8 *)(a1 + i) == 0 )
      break;
  }
  return i;
}

int  ov030_022446c8_usa_body(int a1, int a2, int a3)
{
  int v3;
  int i;
  short v5;
  int v6;

  v3 = a3 - 1;
  for ( i = 0; i < v3; *(u16 *)(a1 + v6) = v5 )
  {
    v5 = *(unsigned char *)(a2 + i);
    if ( *(u8 *)(a2 + i) == 0 )
      break;
    v6 = 2 * i++;
  }
  *(u16 *)(a1 + 2 * i) = 0;
  return i;
}

int ov030_022448b4_usa_call()
{
  int v0;

  GX_SetBankForLCDC(0x1f3u);
  MemFill32(0, 109051904, 0x40000);
  v0 = MemFill32(0, 0x6880000u, 147456);
  GX_DisableBankForLCDC(v0);
  MemFill32(512, 117440512, 1024);
  MemFill32(0, 83886080, 1024);
  MemFill32(512, 0x7000400u, 1024);
  return MemFill32(0, 0x5000400u, 1024);
}

void DWCi_TSKlChangeFunc(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 8u) = arg1;
}

int  ov030_02244c54_usa_call(int a1, int a2)
{
  if ( *(u8 *)(a2 + 17) != 0 )
    target_022438d8((u32 *)(a2 + 12));
  target_02244208((u32 *)a2);
  return target_022428b0(*(unsigned short **)(*(u32 *)0x2255848u + (a1 << 6)), a2);
}

u32 ov030_02244c98_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x2255848u;
    *(volatile u8 *)((v0 + (arg0 << 6)) + 0x38u) = arg1;
    return (v0 + (arg0 << 6));
}

int  ov030_02244d3c_usa_body(int *a1, int a2, char a3, int a4)
{
  if ( (a2 & ~a4) != 0 )
    return 0;
  *a1 = *a1 & ~(a4 << a3) | (a2 << a3);
  return 1;
}
