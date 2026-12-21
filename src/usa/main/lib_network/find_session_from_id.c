/* SSL: finding a kept session by its id. */
#include "wwdiy/net_stack.h"

int OS_RestoreInterrupts();
int MI_CpuCopy8();
extern SslSession gSslSessionCache[SSL_SESSION_CACHE_COUNT];
int OS_DisableInterrupts();
int memcmp();

/* Server side: looks for the session with the id the client named and, if it
 * is there, takes its master secret and marks the connection as cached. */
void find_session_from_id(SslConnection *connection)
{
  int i;
  int irq;
  SslSession *session;

  irq = OS_DisableInterrupts();
  i = 0;
  session = gSslSessionCache;
  connection->sessionCached = 0;
  do
  {
    if (session->valid != 0 && session->ip == 0 && session->port == 0 &&
        memcmp(session, connection->sessionId, sizeof(session->sessionId)) == 0)
    {
      MI_CpuCopy8(session->masterSecret, connection, sizeof(session->masterSecret));
      connection->sessionCached = 1;
      break;
    }
    i += 1;
    session++;
  } while (i < SSL_SESSION_CACHE_COUNT);

  OS_RestoreInterrupts(irq);
}
