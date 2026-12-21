#include "wwdiy/center.h"

/* Whether a new command can be sent: 0 while the last one is registered or
 * on its way (link->commandOut). */
int IsCommandOutIdle(CenterLink *link)
{
  if (link->commandOut.send.base.state == MP_HANDLE_REGISTERED) {
    return 0;
  }
  return (unsigned int)(link->commandOut.send.base.state != MP_HANDLE_ACTIVE);
}
