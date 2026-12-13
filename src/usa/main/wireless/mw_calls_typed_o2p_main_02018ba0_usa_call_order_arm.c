/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsExpectedPacket main_02018ba0_usa_call_order
#define GetPendingByteCount target_02018be8
/* NAMES END */
#include "wwdiy/multiplayer.h"

/* size - progress, or 0 */
extern int GetPendingByteCount();

/* Whether packet `packet` is the one a receiver expects next: the transfer
 * has not started or still has bytes left, and `packet` equals
 * packetIndex. A later packet sets the skipped flag and returns 0, as
 * does an earlier one. */
int IsExpectedPacket(MpRecvHandle *receiver,unsigned packet)

{
  int remaining;
  
  if (((receiver->base.progress == 0) ||
       (remaining = GetPendingByteCount(receiver), remaining != 0)) &&
     (packet >= receiver->base.packetIndex)) {
    if (packet > receiver->base.packetIndex) receiver->skipped = 1; else return 1;
  }
  return 0;
}
