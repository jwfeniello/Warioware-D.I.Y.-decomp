#include "wwdiy/multiplayer_calls.h"

/* Once a frame: counts down the delay of every record that waits to be
 * sent. */
void CountDownMpRecordDelays(MpSRMgr *manager)
{
  unsigned int i;

  for (i = 0; i < manager->queueCount; ++i) {
    MpRecord *record = manager->queue[i];
    if (record->delay != 0)
      --record->delay;
  }
}
