/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSetGameInfoResult main_0201ff60_usa_ghidra_dwarf_records_proto_relocated
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned short u16;

/* The start of every WM callback's data (WMCallback). */
struct WmCallbackHeader {
    u16 apiid;
    u16 errcode;      /* 0x02 */
};

/* The WM_SetGameInfo callback (through Wireless_HandleChannelReplyFlags):
 * records that the call is done and, when it reported an error, that the
 * game info must be sent again. */
void HandleSetGameInfoResult(MpMgr *session,struct WmCallbackHeader *result)

{
  u16 errcode;

  errcode = result->errcode;
  session->gameInfoSetDone = 1;
  session->gameInfoSetRetry = 0;
  if (errcode != 0) {
    session->gameInfoSetRetry = 1;
  }
  return;
}
