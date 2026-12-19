/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define pad_mem main_0207ef3c_usa_call
#define resolve_sub main_0207f9f4_usa_call
#define SSLi_Rc4Crypt main_02081574_usa_call
#define update_digest main_02081a2c_usa_call
#define CPSi_SslConnect main_020826c0_usa_call
#define CPSi_md5_init main_02083160_usa_call
#define CPSi_sha1_init main_02083a20_usa_call
#define CPSi_big_sign main_02083ccc_usa_call
#define get48bits_2 main_0208421c_usa
#define WCM_GetPhase main_020856c0_usa_call
#define WCMi_GetSystemWork main_0208578c_usa
#define WcmInitOption main_02085a54_usa_body
#define WcmKeepAliveAlarm main_02085ca8_usa_call
#define gWcmWork target_021cf50c
#define MI_CpuFill8 target_0209561c
#define CPS_SocDatagramMode target_0207df64
#define CPS_SocBind target_0207df90
#define CPS_SocUse target_0207dff0
#define CPS_SocRelease target_0207e024
#define CPSi_TcpConnectRaw target_0207e078
#define resolve_common target_0207f67c
#define ssl_connect_try target_020825f4
#define CPSi_md5_calc target_020831a8
#define CPSi_sha1_calc target_02083a74
#define CPSi_rc4_crypt target_02083c38
#define count_digits target_02083ca4
#define WCMi_ResetKeepAliveAlarm target_02085c34
#define WCMi_CpsifSendNullPacket target_02087150
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
/* CPS: DHCP and DNS helpers; SSL: start of a connection, the hashes and big
 * numbers; WCM: state of the access point connection. */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallCPSi_md5_init target_02083160
#define CallCPSi_sha1_init target_02083a20

extern int CPS_SocDatagramMode();
extern int CPS_SocBind();
extern int CPS_SocUse();
extern int CPS_SocRelease();
extern int CPSi_TcpConnectRaw();
extern int resolve_common();
extern int ssl_connect_try();
extern int CallCPSi_md5_init();
extern int CPSi_md5_calc();
extern int CallCPSi_sha1_init();
extern int CPSi_sha1_calc();
extern int CPSi_rc4_crypt();
extern int count_digits();
extern int WCMi_ResetKeepAliveAlarm();
extern int WCMi_CpsifSendNullPacket();
extern int OS_DisableInterrupts();
extern int OS_RestoreInterrupts();
extern int MI_CpuFill8();
extern WcmWork *gWcmWork;

#define DNS_TYPE_ADDRESS 1

/* Fills up to `size` bytes with `value` when `used` is less; returns the end
 * (`at` is the address after the bytes used). */
int pad_mem(int value, unsigned int size, int at, unsigned int used)
{
  int end;
  unsigned int rest;

  end = at;
  if ( used < size )
  {
    rest = size - used;
    MI_CpuFill8(at, value, size - used);
    end += rest;
  }
  return end;
}

/* Asks one DNS server for the address of `name`; -1 without a server. */
int resolve_sub(unsigned char *name, int serverIp, int argument)
{
  int ip;

  if ( serverIp == 0 )
    return -1;
  CPS_SocUse();
  CPS_SocDatagramMode();
  CPS_SocBind(0, DNS_PORT, serverIp);
  ip = resolve_common(name, DNS_TYPE_ADDRESS, argument, 0, 0);
  CPS_SocRelease();
  return ip;
}

/* Deciphers received data in place. */
int SSLi_Rc4Crypt(SslConnection *connection, u8 *data, int length)
{
  CPSi_rc4_crypt(&connection->receiveCipher);
  return length;
}

/* Adds a handshake message to the two hashes that "finished" proves. */
int update_digest(SslConnection *connection, u8 *data, int length)
{
  CPSi_sha1_calc(&connection->sha1, data, length);
  return CPSi_md5_calc(&connection->md5, data, length);
}

/* Connects as a client: TCP first, unless that is done, then the SSL
 * handshake. 0 on success. */
int CPSi_SslConnect(CpsSocket *socket)
{
  SslConnection *connection;

  connection = socket->ssl;
  if ( socket->state != CPS_STATE_ESTABLISHED && CPSi_TcpConnectRaw(socket) != 0 )
    return 1;
  connection->state = SSL_STATE_START;
  connection->receiveMac = 0;
  connection->isServer = 0;
  CallCPSi_sha1_init(&connection->sha1);
  CallCPSi_md5_init(&connection->md5);
  return ssl_connect_try(socket);
}

/* Start values of the two hashes. */
int CPSi_md5_init(Md5Context *context)
{
  int b;
  int c;
  int d;

  MI_CpuFill8(context, 0, sizeof(Md5Context));
  b = 0xefcdab89u;
  context->state[0] = 0x67452301u;
  c = 0x98badcfeu;
  context->state[1] = b;
  d = 0x10325476u;
  context->state[2] = c;
  context->state[3] = d;
  return d;
}

int CPSi_sha1_init(Sha1Context *context)
{
  int b;
  int c;
  int d;
  int e;

  MI_CpuFill8(context, 0, sizeof(Sha1Context));
  b = 0xefcdab89u;
  context->state[0] = 0x67452301u;
  c = 0x98badcfeu;
  context->state[1] = b;
  d = 0x10325476u;
  context->state[2] = c;
  e = 0xc3d2e1f0u;
  context->state[3] = d;
  context->state[4] = e;
  return e;
}

/* Sign of a big number of `size` 16-bit digits: -1, 0 or 1. */
int CPSi_big_sign(u16 *number, int size)
{
  if ( (number[size - 1] & 0x8000) != 0 )
    return -1;
  else
    return count_digits(number, size) != 0;
}

/* Two digits, going down from `digit`, as bits 47 to 16 of a 64-bit number.
 * The upper word is returned in r1, where reading `high` leaves it: written
 * as one 64-bit value it compiles differently. */
u32 get48bits_2(volatile u16 *digit)
{
    u32 high = digit[0];
    u32 low = digit[-1];
    return (low << 16);
}

/* Where the connection to the access point stands (WCM_PHASE_*); 0 before
 * the library is started. */
int WCM_GetPhase(int unused)
{
  int irq;
  int phase;

  irq = OS_DisableInterrupts(unused);
  phase = 0;
  if ( gWcmWork != 0 )
    phase = gWcmWork->phase;
  OS_RestoreInterrupts(irq);
  return phase;
}

WcmWork *WCMi_GetSystemWork(void)
{
    return gWcmWork;
}

void WcmInitOption(void)
{
    gWcmWork->option = WCM_DEFAULT_OPTION;
}

/* Alarm: sends an empty packet so that the access point keeps us. */
int WcmKeepAliveAlarm()
{
  int result;

  result = WCMi_CpsifSendNullPacket();
  return WCMi_ResetKeepAliveAlarm(result);
}
