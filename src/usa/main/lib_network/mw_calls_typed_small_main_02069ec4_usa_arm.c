/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2ConnectionSendData main_0206c2a8_usa_call
#define gti2SNDiff main_0206ca30_usa
#define gti2ConnectionMemoryError main_0206cae8_usa_call
#define gti2NewSocketConnection target_0206eb98
#define current_time target_02050664
#define DoSet target_0206a764
#define DoFind target_0206a800
#define gti2ConnectionError target_0206ca40
#define gti2ReceiveMessages target_0206ddcc
#define gti2SocketSend target_0206ee6c
#define gti2SocketConnectionsThink target_0206f0d8
#define gti2FreeClosedConnections target_0206f114
#define strncpy target_020ab4f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int current_time();
extern int target_02069ec4();
extern int DoSet();
extern int DoFind();
extern int target_0206c938();
extern int gti2ConnectionError();
extern int gti2ReceiveMessages();
extern int target_0206e718();
extern int target_0206eb3c();
extern int gti2NewSocketConnection();
extern int gti2SocketSend();
extern int gti2SocketConnectionsThink();
extern int gti2FreeClosedConnections();
extern int strncpy();

int  main_02069ec4_usa_call(int a1, int a2, int a3)
{
  strncpy(a1, a2, a3);
  *(u8 *)(a1 + a3 - 1) = 0;
  return a1 + a3;
}

int  main_0206a23c_usa_call(int *a1, int a2, int a3)
{
  int v3;
  int result;

  v3 = *a1;
  result = target_02069ec4(*a1, a3, 256);
  *(u32 *)(v3 + 1464) = a2;
  return result;
}

int  main_0206a370_usa_call(int a1, int a2, int a3)
{
  int v4;

  v4 = DoFind(a1, a2);
  if ( v4 == 0 )
    return 0;
  *(u32 *)(v4 + 8) = 0;
  return DoSet(v4, a3);
}

int  main_0206a7e0_usa_body(int a1)
{
  if ( a1 == 0 )
    return 0;
  if ( *(u32 *)(a1 + 4) == 2 )
    return *(u32 *)(a1 + 12);
  return a1 + 12;
}

u32 main_0206b91c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    u32 v1 = *(volatile u32 *)(arg0 + 8u);
    return (v0 - v1);
}

int  main_0206b92c_usa_body(int *a1, char a2)
{
  int v2;
  int result;

  v2 = a1[2];
  a1[2] = v2 + 1;
  result = *a1;
  *(u8 *)(result + v2) = a2;
  return result;
}

int  main_0206c0ec_usa_call(int a1, int a2)
{
  int result;

  result = gti2NewSocketConnection();
  if ( result == 0 )
  {
    *(u32 *)(*(u32 *)a2 + 12) = 0;
    *(u32 *)(*(u32 *)a2 + 16) = 1;
    return 0;
  }
  return result;
}

int  main_0206c11c_usa_call(int a1, int a2)
{
  int result;

  result = gti2NewSocketConnection();
  if ( result == 0 )
  {
    *(u32 *)(*(u32 *)a2 + 12) = 2;
    *(u32 *)(*(u32 *)a2 + 16) = 0;
    return 0;
  }
  return result;
}

int  gti2ConnectionSendData(int a1, int a2, int a3)
{
  int v4;

  v4 = gti2SocketSend(*(u32 *)(a1 + 8), *(u32 *)a1, *(unsigned short *)(a1 + 4), a2, a3);
  if ( v4 == 0 )
    return 0;
  *(u32 *)(a1 + 136) = current_time(v4);
  return 1;
}

int  main_0206c62c_usa_call(int a1)
{
  target_0206c938();
  return target_0206eb3c(a1);
}

int  main_0206c644_usa_call(int a1)
{
  int result;

  result = gti2ReceiveMessages();
  if ( result != 0 )
  {
    result = gti2SocketConnectionsThink(a1);
    if ( result != 0 )
      return gti2FreeClosedConnections(a1);
  }
  return result;
}

int  main_0206c97c_usa_body(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 12);
  if ( v1 < 5 )
    return 0;
  if ( v1 == 5 )
    return 1;
  if ( v1 == 6 )
    return 2;
  return 3;
}

u32 main_0206c9a4_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

u32 main_0206c9ac_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return v0;
}

u32 main_0206c9b4_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    return v0;
}

u32 main_0206c9bc_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 8u);
    return v0;
}

u32 main_0206c9c4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x54u);
    return v0;
}

u32 main_0206c9cc_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x54u);
    u32 v1 = *(volatile u32 *)(arg0 + 0x58u);
    return (v0 - v1);
}

u32 main_0206c9dc_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

void main_0206c9e4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x30u) = arg1;
}

void main_0206c9ec_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x40u) = arg1;
}

u32 main_0206c9f4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x40u);
    return v0;
}

u32 gti2SNDiff(u32 arg0, u32 arg1)
{
    return ((s32)((arg0 - arg1) << 16) >> 16);
}

int  gti2ConnectionMemoryError(u32 *a1)
{
  if ( target_0206e718(a1) != 0 )
    return gti2ConnectionError(a1, 1, 4);
  else
    return 0;
}
