/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandlePortSendResult main_0201fe10_usa_lines
#define MpAssertFailed target_0201856c
#define CompleteMpSendRequest target_0201c3f8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned short u16;

/* The fields of WMPortSendCallback this callback reads. */
struct PortSendResult {
    u16 apiid;
    u16 errcode;       /* 0x02 */
    u16 wlCmdID;
    u16 wlResult;
    u16 state;         /* 0x08 */
    u16 port;
    u16 destBitmap;
    u16 restBitmap;    /* 0x0E AIDs the data did not reach */
    unsigned char pad10[0x20 - 0x10];
    u32 arg;           /* 0x20 the id of the MpSendRequest */
};
#define WM_ERRCODE_SEND_QUEUE_FULL 10
#define WM_ERRCODE_SEND_FAILED 15
#define WM_STATECODE_PORT_SEND 20

extern void MpAssertFailed();
extern void CompleteMpSendRequest();

/* WM_SetMPDataToPortEx callback (through
 * Wireless_CompleteChannelRequestWithCopy): completes the send request
 * whose id was passed as the callback argument, as failed when WM
 * reports an error (only a full send queue or a failed send are
 * expected). On success every destination must have been reached. */
void HandlePortSendResult(MpMgr *session,struct PortSendResult *result)

{
  u16 errcode;

  errcode = result->errcode;
  if (errcode != 0) {
    if (errcode != WM_ERRCODE_SEND_QUEUE_FULL && errcode != WM_ERRCODE_SEND_FAILED) {
      MpAssertFailed(0x217a);
    }
    CompleteMpSendRequest(session->srMgr,result->arg,(unsigned char)1);
    return;
  }
  if (result->state != WM_STATECODE_PORT_SEND) {
    MpAssertFailed(0x2185);
  }
  if (result->restBitmap != 0) {
    MpAssertFailed(0x2186);
  }
  CompleteMpSendRequest(session->srMgr,result->arg,(unsigned char)0);
  return;
}
