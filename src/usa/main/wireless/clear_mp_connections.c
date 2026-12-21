#include "wwdiy/multiplayer.h"

/* Clears the flags of every AID's connection entry (MpMgr.connections):
 * field0, the AID and the connected, connected-event and
 * disconnected-event flags. `session` is the MpMgr address as an int and
 * the entry address is byte arithmetic; typed and indexed forms compile
 * differently. */
void ClearMpConnections(int session)

{
  int entry;
  int aid;

  aid = 0;
  do {
    *(unsigned char *)(session + 0x17ca + aid * 0x23) = 0;
    entry = session + 0x17ca + aid * 0x23;  /* &connections[aid] */
    ((MpConnection *)entry)->aid = 0;
    ((MpConnection *)entry)->connected = 0;
    ((MpConnection *)entry)->connectedEvent = 0;
    aid = aid + 1;
    ((MpConnection *)entry)->disconnectedEvent = 0;
  } while (aid < MP_MAX_PEERS);
  return;
}
