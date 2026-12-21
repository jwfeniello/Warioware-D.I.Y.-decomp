#include "wwdiy/multiplayer.h"

/* size - progress, or 0 */
extern int GetMpBytesLeft();

/* Whether packet `packet` is the one a receiver expects next: the transfer
 * has not started or still has bytes left, and `packet` equals
 * packetIndex. A later packet sets the skipped flag and returns 0, as
 * does an earlier one. */
int IsExpectedPacket(MpRecvHandle *receiver,unsigned packet)

{
  int remaining;
  
  if (((receiver->base.progress == 0) ||
       (remaining = GetMpBytesLeft(receiver), remaining != 0)) &&
     (packet >= receiver->base.packetIndex)) {
    if (packet > receiver->base.packetIndex) receiver->skipped = 1; else return 1;
  }
  return 0;
}
