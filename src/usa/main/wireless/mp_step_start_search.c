#include "wwdiy/multiplayer_calls.h"

/* Step from IDLE to SCANNING: forgets the parents found before and scans
 * for new ones, whatever their address (bssid all 0xFF; the plain index
 * compiles differently). */
int MpStepStartSearch(MpMgr *session)
{
  unsigned int i;

  ResetMpChildState(session);
  for (i = 0; i < sizeof(session->scanParam->bssid); ++i)
    ((MpScanParam *)(i + (unsigned)session->scanParam))->bssid[0] = 0xFF;
  return MpStepStartScan(session);
}
