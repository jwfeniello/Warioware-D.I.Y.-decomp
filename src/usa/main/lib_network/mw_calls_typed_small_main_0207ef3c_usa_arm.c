/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define pad_mem main_0207ef3c_usa_call
#define SSLi_Rc4Crypt main_02081574_usa_call
#define update_digest main_02081a2c_usa_call
#define CPSi_SslConnect main_020826c0_usa_call
#define CPSi_md5_init main_02083160_usa_call
#define CPSi_sha1_init main_02083a20_usa_call
#define WCM_GetPhase main_020856c0_usa_call
#define WcmInitOption main_02085a54_usa_body
#define WcmKeepAliveAlarm main_02085ca8_usa_call
#define MI_CpuFill8 target_0209561c
#define CPS_SocBind target_0207df90
#define CPS_SocUse target_0207dff0
#define CPS_SocRelease target_0207e024
#define CPSi_TcpConnectRaw target_0207e078
#define resolve_common target_0207f67c
#define ssl_connect_try target_020825f4
#define CPSi_md5_calc target_020831a8
#define CPSi_sha1_calc target_02083a74
#define CPSi_rc4_crypt target_02083c38
#define WCMi_ResetKeepAliveAlarm target_02085c34
#define WCMi_CpsifSendNullPacket target_02087150
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_0207df64();
extern int CPS_SocBind();
extern int CPS_SocUse();
extern int CPS_SocRelease();
extern int CPSi_TcpConnectRaw();
extern int resolve_common();
extern int ssl_connect_try();
extern int target_02083160();
extern int CPSi_md5_calc();
extern int target_02083a20();
extern int CPSi_sha1_calc();
extern int CPSi_rc4_crypt();
extern int target_02083ca4();
extern int WCMi_ResetKeepAliveAlarm();
extern int WCMi_CpsifSendNullPacket();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int MI_CpuFill8();

int  pad_mem(int a1, unsigned int a2, int a3, unsigned int a4)
{
  int v4;
  unsigned int v5;

  v4 = a3;
  if ( a4 < a2 )
  {
    v5 = a2 - a4;
    MI_CpuFill8(a3, a1, a2 - a4);
    v4 += v5;
  }
  return v4;
}

int  main_0207f9f4_usa_call(unsigned char *a1, int a2, int a3)
{
  int v7;

  if ( a2 == 0 )
    return -1;
  CPS_SocUse();
  target_0207df64();
  CPS_SocBind(0, 53, a2);
  v7 = resolve_common(a1, 1, a3, 0, 0);
  CPS_SocRelease();
  return v7;
}

int  SSLi_Rc4Crypt(int a1, int a2, int a3)
{
  CPSi_rc4_crypt(a1 + 480);
  return a3;
}

int  update_digest(int a1, int a2, int a3)
{
  CPSi_sha1_calc(a1 + 748, a2, a3);
  return CPSi_md5_calc(a1 + 932, a2, a3);
}

int  CPSi_SslConnect(int a1)
{
  int v2;

  v2 = *(u32 *)(a1 + 12);
  if ( *(u8 *)(a1 + 8) != 4 && CPSi_TcpConnectRaw(a1) != 0 )
    return 1;
  *(u8 *)(v2 + 1109) = 0;
  *(u32 *)(v2 + 468) = 0;
  *(u8 *)(v2 + 1108) = 0;
  target_02083a20(v2 + 748);
  target_02083160(v2 + 932);
  return ssl_connect_try(a1);
}

int  CPSi_md5_init(u32 *a1)
{
  int v2;
  int v3;
  int result;

  MI_CpuFill8(a1, 0, 88);
  v2 = 0xefcdab89u;
  *a1 = 0x67452301u;
  v3 = 0x98badcfeu;
  a1[1] = v2;
  result = 0x10325476u;
  a1[2] = v3;
  a1[3] = result;
  return result;
}

int  CPSi_sha1_init(u32 *a1)
{
  int v2;
  int v3;
  int v4;
  int result;

  MI_CpuFill8(a1, 0, 92);
  v2 = 0xefcdab89u;
  *a1 = 0x67452301u;
  v3 = 0x98badcfeu;
  a1[1] = v2;
  v4 = 0x10325476u;
  a1[2] = v3;
  result = 0xc3d2e1f0u;
  a1[3] = v4;
  a1[4] = result;
  return result;
}

int  main_02083ccc_usa_call(int a1, int a2)
{
  if ( (*(u16 *)(a1 + 2 * (a2 - 1)) & 0x8000) != 0 )
    return -1;
  else
    return target_02083ca4(a1, a2) != 0;
}

u32 main_0208421c_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)arg0;
    u32 v1 = *(volatile u16 *)(arg0 + -2u);
    return (v1 << 16);
}

int  WCM_GetPhase(int a1)
{
  int v1;
  int v2;

  v1 = DisableIrq(a1);
  v2 = 0;
  if ( *(u32 *)0x21cf50cu != 0 )
    v2 = *(u32 *)(*(u32 *)0x21cf50cu + 8800);
  SetIrqDisableBit(v1);
  return v2;
}

u32 main_0208578c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21cf50cu;
    return v0;
}

u32 WcmInitOption(void)
{
    u32 v0 = *(volatile u32 *)0x21cf50cu;
    *(volatile u32 *)((v0 + 0x2000u) + 0x264u) = 0xaaa082u;
    return (v0 + 0x2000u);
}

int WcmKeepAliveAlarm()
{
  int v0;

  v0 = WCMi_CpsifSendNullPacket();
  return WCMi_ResetKeepAliveAlarm(v0);
}
