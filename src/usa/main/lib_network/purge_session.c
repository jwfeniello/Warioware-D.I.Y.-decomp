/* SSL: dropping a kept session. */
#include "wwdiy/net_stack.h"

int OS_RestoreInterrupts();
extern SslSession gSslSessionCache[SSL_SESSION_CACHE_COUNT];
int OS_DisableInterrupts();
int memcmp();

/* Forgets the session with the connection's id; the server refused it. */
void purge_session(SslConnection *connection)
{
  int i;
  int irq;
  SslSession *session;

  irq = OS_DisableInterrupts();
  session = gSslSessionCache;
  i = 0;
  do
  {
    if (session->valid != 0 && memcmp(session, connection->sessionId, sizeof(session->sessionId)) == 0)
    {
      session->valid = 0;
      break;
    }
    i += 1;
    session++;
  } while (i < SSL_SESSION_CACHE_COUNT);

  OS_RestoreInterrupts(irq);
}
