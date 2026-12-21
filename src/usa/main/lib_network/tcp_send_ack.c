/* CPS: TCP helpers. */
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
