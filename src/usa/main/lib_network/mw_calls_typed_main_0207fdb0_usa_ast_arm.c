/* SSL: dropping a kept session. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define purge_session main_0207fdb0_usa_ast
#define OS_RestoreInterrupts target_02094b80
#define gSslSessionCache target_021cf388
#define OS_DisableInterrupts target_02094b6c
#define memcmp target_020a8d1c
/* NAMES END */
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
