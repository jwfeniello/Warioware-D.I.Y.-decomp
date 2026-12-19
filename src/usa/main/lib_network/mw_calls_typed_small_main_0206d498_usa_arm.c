/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define qr2_keybuffer_add main_02071268_usa_body
#define encode_ct main_02071474_usa_body
#define qr_add_packet_header main_020716c4_usa_body
#define qr_build_query_reply main_02071aa8_usa_call
#define qr_build_partial_query_reply target_02071844
#define current_time target_02050664
#define gti2SocketErrorCallback target_0206ba14
#define qr2_check_queries target_02070fc8
#define qr2_check_send_heartbeat target_02071074
#define qr2_expire_ip_verify target_020722a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int current_time();
extern int gti2SocketErrorCallback();
extern int target_0206c938();
extern int target_0206eb3c();
extern int qr2_check_queries();
extern int qr2_check_send_heartbeat();
extern int qr_build_partial_query_reply();
extern int qr2_expire_ip_verify();

int  main_0206d498_usa_call(int a1)
{
  int result;

  result = *(u32 *)(a1 + 144);
  if ( result == 0 )
  {
    *(u32 *)(a1 + 144) = 1;
    result = current_time(1);
    *(u32 *)(a1 + 148) = result;
  }
  return result;
}

void main_0206eb80_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x20u) = arg1;
}

void  main_0206f14c_usa_call(u32 *a1)
{
  if ( a1[6] == 0 )
  {
    a1[6] = 1;
    target_0206c938((int)a1);
    if ( gti2SocketErrorCallback(a1) != 0 )
      target_0206eb3c((int)a1);
  }
}

void main_0206f47c_usa_call(void)
{
}

int  main_02070f44_usa_call(int result, int a2)
{
  if ( result == 0 )
    result = (int)*(u32 *)0x20c5bacu;
  *(u32 *)(result + 160) = a2;
  return result;
}

int  main_02070f5c_usa_call(int result, int a2)
{
  if ( result == 0 )
    result = (int)*(u32 *)0x20c5bacu;
  *(u32 *)(result + 164) = a2;
  return result;
}

int  main_02070f74_usa_call(int result, int a2)
{
  if ( result == 0 )
    result = (int)*(u32 *)0x20c5bacu;
  *(u32 *)(result + 168) = a2;
  return result;
}

int  main_02070f8c_usa_call(int a1)
{
  int v1;

  v1 = a1;
  if ( a1 == 0 )
    v1 = (int)*(u32 *)0x20c5bacu;
  if ( *(u32 *)(v1 + 188) != 0 )
    qr2_check_send_heartbeat(v1);
  qr2_check_queries(v1);
  return qr2_expire_ip_verify(v1);
}

int  qr2_keybuffer_add(int a1, int a2)
{
  int v2;

  v2 = *(u32 *)(a1 + 256);
  if ( v2 >= 254 )
    return 0;
  if ( a2 < 1 || a2 > 254 )
    return 0;
  *(u32 *)(a1 + 256) = v2 + 1;
  *(u8 *)(a1 + v2) = a2;
  return 1;
}

int  encode_ct(unsigned int a1)
{
  if ( a1 < 0x1A )
    return (unsigned char)(a1 + 65);
  if ( a1 < 0x34 )
    return (unsigned char)(a1 + 71);
  if ( a1 < 0x3E )
    return (unsigned char)(a1 - 4);
  if ( a1 == 62 )
    return 43;
  if ( a1 == 63 )
    return 47;
  return 0;
}

void qr_add_packet_header(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u8 *)arg0 = arg1;
    u32 v1 = *(volatile u8 *)arg2;
    u32 v2 = *(volatile u8 *)(arg2 + 1u);
    *(volatile u8 *)(arg0 + 1u) = v1;
    *(volatile u8 *)(arg0 + 2u) = v2;
    u32 v5 = *(volatile u8 *)(arg2 + 2u);
    u32 v6 = *(volatile u8 *)(arg2 + 3u);
    *(volatile u8 *)(arg0 + 3u) = v5;
    *(volatile u8 *)(arg0 + 4u) = v6;
    *(volatile u32 *)(arg0 + 0x578u) = 5u;
}

unsigned int  qr_build_query_reply(unsigned int a1, int a2, int a3, u8 *a4, int a5, u8 *a6, int a7, u8 *a8)
{
  qr_build_partial_query_reply(a1, a2, 0, a3, a4);
  qr_build_partial_query_reply(a1, a2, 1, a5, a6);
  return qr_build_partial_query_reply(a1, a2, 2, a7, a8);
}
