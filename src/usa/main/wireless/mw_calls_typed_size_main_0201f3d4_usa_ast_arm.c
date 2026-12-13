/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureNextChannel main_0201f3d4_usa_ast
#define RaiseMpError target_0201ef74
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"

/* target_0209eabc (0x0209eabc) is WM_GetAllowedChannel: a bit mask of
 * the allowed channels (bit n = channel n + 1), 0x8000 before WM_Init.
 * target_020a0a8c (0x020a0a8c) is WM_MeasureChannel(callback,
 * ccaMode, edThreshold, channel, measureTime). Renames are proposed. */
extern int target_0209eabc();
extern int target_020a0a8c();
extern void MpAssertFailed();
extern void RaiseMpError();

#define WM_GET_ALLOWED_CHANNEL_BEFORE_INIT 0x8000
#define WM_ERRCODE_OPERATING 2

/* Starts measuring how busy the next allowed channel from *channel on is
 * (advancing *channel to it), for 30 ms with CCA mode 3 and ED threshold
 * 17; the result goes to Wireless_HandleChannelEvent (0x0201fc64, passed
 * as a number as matched). Returns 1 when the measurement runs, 0 when no
 * channel is left (*channel > 16) or on an error (MP_ERROR_FATAL when no
 * channel is allowed, MP_ERROR_WM_FAILED when the call fails). */
int MeasureNextChannel(MpMgr *session, unsigned short *channel)
{
  int allowed = target_0209eabc();
  if (allowed == WM_GET_ALLOWED_CHANNEL_BEFORE_INIT) {
    MpAssertFailed(7469);
    RaiseMpError(session, MP_ERROR_FATAL);
    return 0;
  }
  if (allowed == 0) {
    RaiseMpError(session, MP_ERROR_FATAL);
    return 0;
  }
  while ((allowed & (1 << (*channel - 1))) == 0) {
    if (++*channel > 16)
      return 0;
  }
  if (target_020a0a8c(0x0201fc64u, 3, 17, *channel, 30) == WM_ERRCODE_OPERATING)
    return 1;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return 0;
}
