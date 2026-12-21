#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern MpMgr *target_021a2b34;   /* gMpMgr, the session object */

/* 1 when the manager has an AID (is connected), the session has no error
 * and no state step or error is pending. */
s32 IsWirelessPeerIdle(MpSRMgr *manager)
{
  MpMgr *session;
  int error;
  session = target_021a2b34;
  if ((u32)manager->myAid < MP_NO_AID)
  {
    error = session->error;
    if ((error == 0) && (session->busy == 0))
    {
      return 1;
    }
  }
  return 0;
}
