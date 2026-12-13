/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocMpWmBuffers main_0201d954_usa_AllocChannelBuffers
#define MpAssertFailed target_0201856c
#define AllocChannelBufferAligned target_0201e23c
#define GetMpParentPacketSize target_0201d3ec
#define GetMpChildPacketSize target_0201d454
#define InitChannelBuffers target_02019e60
#define ClearChannelFlags target_0201ea50
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8; typedef unsigned int u32;
extern "C" void MpAssertFailed(int);
extern "C" void *AllocChannelBufferAligned(MpMgr *, u32);
extern "C" u32 GetMpParentPacketSize(MpSRMgr *);
extern "C" u32 GetMpChildPacketSize(MpSRMgr *);
extern "C" void InitChannelBuffers(MpSRMgr *);
extern "C" void ClearChannelFlags(MpMgr *);

template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }

/* Allocates the WM buffers once: the system buffer and the MP receive and
 * send buffers, each 32-byte aligned (asserted). The receive buffer holds
 * two of the larger of a parent's receive buffer (field24 child packets)
 * and a child's (one parent packet), the send buffer the larger of the
 * two packets; the constants are the WM header sizes (probably). Then the
 * send/receive manager sets up its own buffers. The first test reads
 * wmBuffer through a volatile pointer, as matched. */
extern "C" void AllocMpWmBuffers(MpMgr *session)
{
    if (*(void *volatile *)&session->wmBuffer != 0) return;
    if (session->wmBuffer != 0) MpAssertFailed(0x14be);
    if (session->mpRecvBuffer != 0) MpAssertFailed(0x14bf);
    if (session->mpSendBuffer != 0) MpAssertFailed(0x14c0);
    session->wmBuffer = AllocChannelBufferAligned(session, MP_WM_SYSTEM_BUFFER_SIZE);
    if ((u32)session->wmBuffer & 0x1f) MpAssertFailed(0x14c6);
    u32 parentPacket = GetMpParentPacketSize(session->srMgr);
    u32 childPacket = GetMpChildPacketSize(session->srMgr);
    u32 x, y;
    x = (((childPacket + 0xe) * session->field24 + 0x29) & ~0x1fu) * 2;
    y = ((parentPacket + 0x55) & ~0x1fu) * 2;
    session->mpRecvBufferSize = Max(x, y);
    session->mpRecvBufferSize = (session->mpRecvBufferSize + 0x3f) & ~0x3fu;
    x = (parentPacket + 0x23) & ~0x1fu;
    y = (childPacket + 0x21) & ~0x1fu;
    session->mpSendBufferSize = Max(x, y);
    session->mpSendBufferSize = (session->mpSendBufferSize + 0x1f) & ~0x1fu;
    session->mpRecvBuffer = AllocChannelBufferAligned(session, session->mpRecvBufferSize);
    session->mpSendBuffer = AllocChannelBufferAligned(session, session->mpSendBufferSize);
    if ((u32)session->mpRecvBuffer & 0x1f) MpAssertFailed(0x14e8);
    if ((u32)session->mpSendBuffer & 0x1f) MpAssertFailed(0x14e9);
    if (session->srMgr == 0) MpAssertFailed(0x14f2);
    InitChannelBuffers(session->srMgr);
    ClearChannelFlags(session);
}
