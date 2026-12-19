/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GX_DispOff target_0208fd44
#define PM_SetLCDPower target_0209c234
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int GX_DispOff();
extern int PM_SetLCDPower();
extern int target_02229794();
extern int target_022297a8();
extern int target_02229808();
extern int target_02229820();
extern int target_0222c8b4();
extern int target_0222ca90();
extern int target_0222cc60();
extern int target_0222ce9c();
extern int target_0222de28();
extern int target_0222ebc0();
extern int target_0222ecec();
extern int target_0222ecf0();
extern int target_0222f098();
extern int target_0222f0d0();
extern int target_0222f0d4();
extern int target_0223d1b4();
extern int target_02240f24();
extern int target_02241e3c();
extern int target_02242078();
extern int target_022421d8();
extern int target_02242388();
extern int target_022428b0();
extern int target_022429a8();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_02242d74();
extern int target_022434d0();
extern int target_02243844();
extern int target_022439d4();
extern int target_02243cbc();
extern int target_0224415c();
extern int target_02244374();
extern int target_022447c4();
extern int target_02244964();
extern int target_02244a88();
extern int target_02244c20();
extern int target_02244c28();

int ov030_0222c578_usa_call()
{
  target_02242388(*(u32 *)(*(u32 *)0x22556c0u + 88));
  return target_02244c20(*(u32 *)(*(u32 *)0x22556c0u + 92), 0x222d498u);
}

u32 ov030_0222c5ac_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x60u);
    return v1;
}

void ov030_0222c5c0_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x66u) = arg0;
}

void ov030_0222c5d4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x67u) = arg0;
}

void ov030_0222c5e8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x68u) = arg0;
}

int ov030_0222c89c_usa_call()
{
  int v0;
  int v1;
  int v2;

  v0 = target_0222c8b4();
  v1 = target_0222ca90(v0);
  v2 = target_0222cc60(v1);
  return target_0222ce9c(v2);
}

int ov030_0222ddd0_usa_call()
{
  int v0;
  int v1;
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;
  int v7;
  int v8;
  int v9;
  int v10;

  GX_DispOff();
  *(u32 *)0x4001000u &= ~0x10000u;
  target_02244964();
  v0 = PM_SetLCDPower(1);
  v1 = target_022439d4(v0);
  v2 = target_0224415c(v1);
  v3 = target_0223d1b4(v2);
  v4 = target_022421d8(v3);
  v5 = target_02244374(v4);
  v6 = target_02242d74(v5);
  v7 = target_022429a8(v6);
  v8 = target_02241e3c(v7);
  v9 = target_02244a88(v8);
  v10 = target_02243844(v9);
  return target_022447c4(v10);
}

u32 ov030_0222deb0_usa(void)
{
    u32 v0 = *(volatile u8 *)0x22556ccu;
    return v0;
}

int  ov030_0222dff0_usa_call(int a1)
{
  target_02242078(*(u32 *)(a1 + 8));
  return target_022428b0(*(u32 *)(*(u32 *)0x22556ecu + 96), a1);
}

int  ov030_0222e16c_usa_call(int a1)
{
  int result;

  result = target_02240f24();
  if ( result != 0 )
  {
    *(u8 *)(*(u32 *)0x22556f0u + 123553) = 1;
    return target_02244c28(0, a1);
  }
  return result;
}

void ov030_0222e1c4_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556f0u;
    *(volatile u32 *)((v0 + 0x1e000u) + 0x298u) = arg0;
}

u32 ov030_0222e1e8_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22556f0u;
    return ((v0 + 0x2280u) + 0x1c000u);
}

int ov030_0222e64c_usa_call()
{
  target_022429e0(3, 1, 63, 20);
  target_022429e0(3, 0, 63, 20);
  return target_0222de28((int)0x222e688u);
}

int ov030_0222e8dc_usa_call()
{
  target_022429e0(2, 1, 2, 20);
  target_022429e0(2, 0, 2, 20);
  return target_0222de28((int)0x222e918u);
}

int ov030_0222eaf4_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 20, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 20);
  return target_0222de28((int)0x222eb48u);
}

int ov030_0222eb84_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x222ebacu);
  }
  return result;
}

int ov030_0222ebac_usa_call()
{
  int v0;
  int v1;

  v0 = target_0222ebc0();
  v1 = target_0222ecec(v0);
  return target_0222ecf0(v1);
}

void ov030_0222ecec_usa_call(void)
{
}

int ov030_0222ed40_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x222ed60u);
}

int ov030_0222ed60_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 22, 8);
    return target_0222de28((int)0x222edacu);
  }
  return result;
}

int ov030_0222efcc_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x222f020u);
}

int ov030_0222f05c_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x222f084u);
  }
  return result;
}

int ov030_0222f084_usa_call()
{
  int v0;
  int v1;

  v0 = target_0222f098();
  v1 = target_0222f0d0(v0);
  return target_0222f0d4(v1);
}

int ov030_0222f098_usa_call()
{
  int result;

  if ( target_02243cbc(1) != 0 )
    target_022297a8(1);
  result = target_02243cbc(2);
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}
