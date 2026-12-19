/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AOSS_Bind ov030_02224f44_usa_typed
#define aoss_SendMessage ov030_022245f0_usa_typed
#define AOSS_StatusExclusion target_02223d0d
#define aoss_AstsSetInitReq target_02224645
#define aoss_AstsSetSecureReq target_02224789
#define aoss_AstsRestartReq target_02224865
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern int AOSS_StatusExclusion();
extern int aoss_AstsSetInitReq();
extern int aoss_AstsSetSecureReq();
extern int aoss_AstsRestartReq();
extern void target_0207a620();         /* SOC_Bind */

void AOSS_Bind(int socket, u8 *address, int length)
{
  address[0] = length;
  target_0207a620(socket, address);
}

/* Sends the request of one of the three steps of AOSS. */
int aoss_SendMessage(int step, void *endpoints, int sequence, int socket)
{
  switch ( step )
  {
    case 0:
      AOSS_StatusExclusion(2);
      return aoss_AstsSetInitReq(endpoints, sequence, socket);
    case 1:
      AOSS_StatusExclusion(3);
      return aoss_AstsSetSecureReq(endpoints, sequence, socket);
    case 2:
      AOSS_StatusExclusion(5);
      return aoss_AstsRestartReq(endpoints, sequence, socket);
    default:
      return -1;
  }
}
