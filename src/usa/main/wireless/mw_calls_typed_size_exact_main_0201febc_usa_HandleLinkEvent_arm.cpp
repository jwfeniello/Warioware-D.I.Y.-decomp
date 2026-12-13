/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandlePortRecvEvent main_0201febc_usa_HandleLinkEvent
#define CopyLinkPoolElement target_0201aa3c
#define RaiseMpError target_0201ef74
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
/* The fields of WMPortRecvCallback this callback reads. */
struct PortRecvEvent {
    u16 apiid;
    u16 errcode;      /* 0x02 */
    u16 state;        /* 0x04 WM_STATECODE_... */
    u16 port;         /* 0x06 */
    u8 pad08[4];      /* 0x08 recvBuf */
    u32 data;         /* 0x0C the packet */
    u16 length;       /* 0x10 */
    u16 aid;          /* 0x12 sender */
};
/* WM state codes seen by the port callback. */
enum {
    WM_STATECODE_CONNECTED = 7,
    WM_STATECODE_DISCONNECTED = 9,
    WM_STATECODE_PORT_RECV = 21,
    WM_STATECODE_PORT_INIT = 25,
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26
};
extern "C" int CopyLinkPoolElement(MpSRMgr *, u32 aid, u32 data, u32 length);
extern "C" void RaiseMpError(MpMgr *, int);

/* Callback of WM port 12 (through Wireless_HandleLinkEvent): a received
 * packet is copied into the send/receive manager's received-packet ring;
 * when it does not fit the session gets MP_ERROR_WM_FAILED. Other events
 * and errors are ignored. */
extern "C" void HandlePortRecvEvent(MpMgr *session, PortRecvEvent *e)
{
    if (e->errcode != 0) return;
    switch (e->state) {
    case WM_STATECODE_CONNECTED:
    case WM_STATECODE_DISCONNECTED:
        break;
    case WM_STATECODE_PORT_RECV:
        if (CopyLinkPoolElement(session->srMgr, e->aid, e->data, e->length) == 0)
            RaiseMpError(session, MP_ERROR_WM_FAILED);
        break;
    case WM_STATECODE_PORT_INIT:
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        break;
    }
}
