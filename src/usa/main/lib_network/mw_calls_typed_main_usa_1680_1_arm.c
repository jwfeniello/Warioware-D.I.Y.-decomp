/* CPS: TCP helpers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define tcp_send_finack main_0207cd6c_usa_typed
#define no_need_inq main_0207ccc8_usa_typed
#define dt_rst main_0207d5e4_usa_typed
#define tcp_send_ack main_0207cd58_usa_typed
#define tcp_send_handshake target_0207cce4
#define get_targetip target_0207b504
#define inq_arpcache target_0207b9d0
#define find_socket target_0207cbe0
#define OS_WakeupThreadDirect target_020934dc
#define OS_YieldThread target_02093548
/* NAMES END */
#include "wwdiy/net_stack.h"

extern int get_targetip();
extern int inq_arpcache();
extern CpsSocket *find_socket();
extern int tcp_send_handshake();
extern int OS_WakeupThreadDirect();
extern int OS_YieldThread();

/* Sends FIN and ACK: we have nothing more to send. */
int tcp_send_finack(CpsSocket *socket, int urgent)
{
  return tcp_send_handshake(socket, TCP_ACK | TCP_FIN, urgent);
}

/* Not 0 if the MAC address for `ip` is known, or none is needed. */
int no_need_inq(int ip)
{
  int target;

  target = get_targetip(ip);
  if ( target != 0 )
    return inq_arpcache(target);
  else
    return 1;
}

/* An RST packet came: closes the socket it is for and wakes a thread that
 * waits to connect or to receive. (The return value is left over.) */
int dt_rst(u8 *ipHeader, u8 *tcpHeader)
{
  int result;
  CpsSocket *socket;

  socket = find_socket(ipHeader, tcpHeader);
  result = (int)socket;
  if ( socket != 0 )
  {
    OS_YieldThread();
    socket->state = CPS_STATE_CLOSED;
    result = socket->blockType - 1;
    if ( (unsigned int)result <= 1 )
    {
      socket->blockType = 0;
      return OS_WakeupThreadDirect(socket->thread);
    }
  }
  return result;
}

int tcp_send_ack(CpsSocket *socket, int urgent)
{
  return tcp_send_handshake(socket, TCP_ACK, urgent);
}
