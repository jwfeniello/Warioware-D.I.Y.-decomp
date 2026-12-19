/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MI_CpuFill8 target_0209561c
#define WM_EndMP target_0209fa44
#define HaltForever target_02094ec0
#define WirelessStartWithCallback target_0209f018
#define SendWmCommand9 target_0209f228
#define WM_Disconnect target_0209f5b0
#define HaltIfNotInitializedLocked target_020a4de4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_020913f0();
extern int HaltForever();
extern int MI_CpuFill8();
extern int target_0209da1c();
extern int WirelessStartWithCallback();
extern int SendWmCommand9();
extern int WM_Disconnect();
extern int WM_EndMP();
extern int target_020a4ce8();
extern int HaltIfNotInitializedLocked();
extern int target_0223f1a4();
extern int target_0223f4c8();
extern int target_0223fa70();
extern int target_0223fcd0();
extern int target_0223fd4c();
extern int target_02240550();
extern int target_02240bdc();
extern int target_02240cc0();
extern int target_02240de4();
extern int target_022419e4();
extern int target_02242718();
extern int target_022438b4();
extern int target_022443a0();
extern int target_02244b80();

u32 ov030_0223e804_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557bcu;
    u32 v1 = *(volatile s8 *)(v0 + 0x1bu);
    return v1;
}

int  ov030_0223f15c_usa_call(int a1, int a2)
{
  int result;

  target_0223fa70(2);
  if ( target_020a4ce8(a2) != 0 )
    return target_0223fa70(7);
  result = target_0223f1a4(a1);
  if ( result == 0 )
    return HaltForever();
  return result;
}

int ov030_0223f708_usa_call()
{
  int v0;

  v0 = target_0223fa70(6);
  return HaltIfNotInitializedLocked(v0);
}

void ov030_0223fa70_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557c0u;
    *(volatile u16 *)v0 = arg0;
}

u32 ov030_0223fa84_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557c0u;
    u32 v1 = *(volatile u16 *)v0;
    return v1;
}

int ov030_022402bc_usa_call()
{
  int v0;

  target_0223fcd0(3);
  v0 = WM_EndMP(0x22402ecu);
  if ( v0 == 2 )
    return 1;
  target_0223fd4c(v0);
  return 0;
}

int ov030_02240340_usa_call()
{
  int v0;

  v0 = SendWmCommand9(0x2240368u);
  if ( v0 == 2 )
    return 1;
  target_0223fd4c(v0);
  return 0;
}

int ov030_022403dc_usa_call()
{
  int v0;

  target_0223fcd0(3);
  v0 = WM_EndMP(0x224040cu);
  if ( v0 == 2 )
    return 1;
  target_0223fd4c(v0);
  return 0;
}

int ov030_02240440_usa_call()
{
  int v0;
  int v2;

  target_0223fcd0(3);
  v0 = WM_Disconnect(0x2240478u, 0);
  if ( v0 == 2 )
    return 1;
  v2 = target_0223fd4c(v0);
  target_02240cc0(v2);
  return 0;
}

int ov030_0224049c_usa_call()
{
  int v0;

  target_0223fcd0(3);
  v0 = WirelessStartWithCallback(0x22404ccu);
  if ( v0 == 2 )
    return 1;
  target_0223fd4c(v0);
  return 0;
}

int ov030_022410c8_usa_call()
{
  if ( *(u8 *)(*(u32 *)0x22557ccu + 2704) != 5 )
    return 0;
  *(u8 *)(*(u32 *)0x22557ccu + 2704) = 6;
  target_0223f4c8();
  return 1;
}

int ov030_02241758_usa_call()
{
  int result;

  target_022419e4();
  target_02240bdc((int)0x22419a8u);
  result = *(u32 *)0x22557ccu;
  *(u8 *)(*(u32 *)0x22557ccu + 2704) = 8;
  return result;
}

u32 ov030_02241960_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557ccu;
    *(volatile u8 *)(v0 + 0xa90u) = 0xcu;
    return v0;
}

int ov030_02241978_usa_call()
{
  if ( target_02240550() != 1 )
    return 0;
  target_02240de4();
  *(u8 *)(*(u32 *)0x22557ccu + 2704) = 1;
  return 1;
}

int ov030_022419e4_usa_call()
{
  int result;

  MI_CpuFill8(*(u32 *)0x22557ccu + 256, 0, 256);
  MI_CpuFill8(*(u32 *)0x22557ccu, 0, 256);
  result = *(u32 *)0x22557ccu;
  *(u32 *)(*(u32 *)0x22557ccu + 2736) = *(u32 *)0x22557ccu;
  return result;
}

u32 ov030_02241c74_usa_body(void)
{
    u32 v0 = *(volatile u32 *)0x22557ccu;
    u32 v1 = *(volatile u16 *)((v0 + 0x100u) + 0x44u);
    return v1;
}

int  ov030_02241f2c_usa_call(int a1, int a2, int a3, int a4)
{
  target_0209da1c(-1, a3 + *(u32 *)(a1 + 40), a2, a4, 0x2241f6cu, a1, 1);
  return 6;
}

u32 ov030_02241f7c_usa_call(void)
{
    return 1u;
}

u32 ov030_02242408_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)(arg0 + 8u);
    return (v0 + (arg1 << 3));
}

u32 ov030_02242414_usa(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0xcu);
    return v0;
}

int  ov030_02242690_usa_call(int a1, int a2, unsigned int *a3, u32 *a4)
{
  int v4;
  int result;

  v4 = *(u32 *)(a1 + 8);
  *a3 = (*(u32 *)(v4 + 8 * a2) & (unsigned int)0x1ff0000u) >> 16;
  result = (unsigned char)*(u32 *)(v4 + 8 * a2);
  *a4 = result;
  return result;
}

int  ov030_022427ac_usa_call(int a1, int a2)
{
  int v4;

  v4 = target_022443a0();
  target_02242718(a1, a2, v4);
  return v4;
}

int ov030_02242960_usa_call()
{
  *(u32 *)0x22557e0u = target_022438b4(24, 4);
  target_020913f0(0x4000050u, 63, 16);
  return target_020913f0(0x4001050u, 63, 16);
}

int  ov030_02242be0_usa_call(short a1)
{
  int v2;

  v2 = *(u32 *)0x22557e0u;
  if ( *(u8 *)(*(u32 *)0x22557e0u + 9) != 0 )
    return 0;
  *(u32 *)v2 = target_02244b80(1, 0x2242c38u, *(u32 *)0x22557e0u, 200);
  *(u16 *)(v2 + 4) = 0;
  *(u16 *)(v2 + 6) = a1;
  *(u8 *)(v2 + 9) = 1;
  return 1;
}
