/* SSL: the server's first message. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define rcv_server_hello main_02080ac0_usa_RecoveredRoutine
#define MI_CpuCopy8 target_020956d8
#define memcmp target_020a8d1c
#define purge_session target_0207fdb0
/* NAMES END */
#include "wwdiy/net_stack.h"

extern int memcmp();
extern void purge_session();
extern void MI_CpuCopy8();

#define SSL_SESSION_ID_SIZE 32

/* Server hello: version (2 bytes), random (32), length of the session id,
 * the id, the cipher suite. If the id is the one we named, the old session
 * goes on; else the old one is dropped and the new id kept. */
void rcv_server_hello(SslConnection *connection, u8 *message)
{
  int wasCached;
  char isCached;
  int idLength;
  u8 *id;

  MI_CpuCopy8(message + 2, connection->serverRandom, 0x20u);
  wasCached = connection->sessionCached;
  idLength = message[34] & 0xFFFFu;
  id = message + 35;
  if (connection->sessionCached != 0 && idLength == SSL_SESSION_ID_SIZE &&
      memcmp(connection->sessionId, id, SSL_SESSION_ID_SIZE) == 0)
  {
    connection->reuseSession = 1;
  }
  else
  {
    if (wasCached != 0)
    {
      purge_session(connection);
    }
    if (idLength != 0)
    {
      MI_CpuCopy8(id, connection->sessionId, SSL_SESSION_ID_SIZE);
      isCached = 1;
    }
    else
    {
      isCached = 0;
    }
    connection->sessionCached = isCached;
    connection->reuseSession = 0;
  }
  connection->method = (id[idLength] << 8) + *(id + idLength + 1);
  connection->state = SSL_STATE_SERVER_HELLO;
}
