/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_RestartFromTimeout ov030_0221fde8_usa_call
#define DWCi_CloseAllConnectionsByTimeout ov030_0221ff4c_usa_call
#define DWCi_HandleQR2Error ov030_02221088_usa_call
#define DWCi_QR2PlayerKeyCallback ov030_02221418_usa_call
#define DWCi_QR2TeamKeyCallback ov030_0222141c_usa_call
#define DWCi_QR2CountCallback ov030_022214c4_usa_call
#define DWCi_QR2PublicAddrCallback ov030_022214d8_usa_call
#define DWCi_NNProgressCallback ov030_022216b8_usa_call
#define DWCs_InitSendPool ov030_02221b44_usa
#define DWCs_EncodeHeader ov030_02221f70_usa_call
#define DWCs_GetTransConnection ov030_022222f8_usa_call
#define DWCs_GetSendState ov030_02222310_usa_call
#define DWCs_GetRecvState ov030_0222232c_usa_call
#define DWCs_GetOutgoingBufferFreeSize ov030_0222272c_usa_call
#define DWC_ProcessGHTTP ov030_022227b4_usa_call
#define DWCi_GetMatchCnt target_02221b20
#define gSendPool target_02253194
#define gTransport target_0225319c
#define strncpy target_020ab4f0
#define DWCi_IsError target_02215b50
#define DWCi_SetError target_02215b6c
#define DWC_GetState target_02217898
#define DWCi_GetGT2Connection target_0221797c
#define DWCi_StopLogin target_0221854c
#define DWCi_StopFriendProcess target_02219534
#define DWCi_StopMatching target_0221bebc
#define DWCi_RestartFromCancel target_0221fce8
#define gTransportMagic target_02250950
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_DWCi_CloseAllConnectionsByTimeout target_0221ff4c

extern int target_0205a3c8();          /* ghttpThink */
extern int target_0206c938();          /* gt2CloseAllConnectionsHard */
extern int target_0206c9cc();          /* gt2GetOutgoingBufferFreeSpace */
extern int strncpy();
extern int DWCi_IsError();
extern int DWCi_SetError();
extern int DWC_GetState();
extern int DWCi_GetGT2Connection();
extern int DWCi_StopLogin();
extern int DWCi_StopFriendProcess();
extern int DWCi_StopMatching();
extern int DWCi_RestartFromCancel();
extern int Call_DWCi_CloseAllConnectionsByTimeout();
extern MatchControl *DWCi_GetMatchCnt();
extern SendPool gSendPool;
extern Transport *gTransport;
extern char gTransportMagic[];         /* "DT" */

/* Somebody did not answer in time: all connections are closed and the search
 * begins again (not in a game that others can join). */
int DWCi_RestartFromTimeout(void)
{
  int result;

  result = DWCi_GetMatchCnt()->matchType;
  if ( result != MATCH_TYPE_SC_SERVER )
  {
    result = DWCi_GetMatchCnt()->matchType;
    if ( result != MATCH_TYPE_SC_CLIENT )
    {
      Call_DWCi_CloseAllConnectionsByTimeout();
      return DWCi_RestartFromCancel(1);
    }
  }
  return result;
}

/* closeState 2 tells the callbacks what the connections were closed for. */
int DWCi_CloseAllConnectionsByTimeout(void)
{
  MatchControl *match;

  DWCi_GetMatchCnt()->closeState = 2;
  target_0206c938(*DWCi_GetMatchCnt()->gt2Socket);
  match = DWCi_GetMatchCnt();
  match->closeState = 0;
  return (int)match;
}

/* Ends what is going on if GameSpy's server reporting failed; the code's
 * thousands say what that was. */
int DWCi_HandleQR2Error(int qr2Error)
{
  int detail;
  int error;
  int state;

  if ( qr2Error == 0 )
    return 0;
  switch ( qr2Error )
  {
    case 1:                    /* socket */
      error = DWC_ERROR_NETWORK;
      detail = -50;
      break;
    case 2:                    /* bind */
      error = DWC_ERROR_NETWORK;
      detail = -60;
      break;
    case 3:                    /* name server */
      error = DWC_ERROR_NETWORK;
      detail = -30;
      break;
    case 4:                    /* connection */
      error = DWC_ERROR_NETWORK;
      detail = -80;
      break;
    case 5:                    /* the server did not call back */
      error = DWC_ERROR_NETWORK;
      detail = -20;
      break;
    default:
      break;
  }
  state = DWC_GetState();
  switch ( state )
  {
    case DWC_STATE_LOGIN:
      DWCi_StopLogin(error, detail - 64000);
      break;
    case DWC_STATE_UPDATE_SERVERS:
      DWCi_StopFriendProcess(error, detail + 0xfffedef0u);     /* -74000 */
      break;
    case DWC_STATE_MATCHING:
      DWCi_StopMatching(error, detail + 0xfffeb7e0u);          /* -84000 */
      break;
    default:
      DWCi_SetError(error, detail + 0xfffe90d0u);              /* -94000 */
      break;
  }
  return qr2Error;
}

/* Server reporting without keys for players or teams. */
void DWCi_QR2PlayerKeyCallback(void)
{
}

void DWCi_QR2TeamKeyCallback(void)
{
}

u32 DWCi_QR2CountCallback(void)
{
    return 0u;
}

/* The server told this DS's own address as the internet sees it. */
int DWCi_QR2PublicAddrCallback(u32 ip, u16 port)
{
  MatchControl *match;

  DWCi_GetMatchCnt()->publicIp = ip;
  match = DWCi_GetMatchCnt();
  match->publicPort = port;
  return (int)match;
}

void DWCi_NNProgressCallback(void)
{
}

/* No messages wait to be sent. */
u32 DWCs_InitSendPool(void)
{
    *(volatile u32 *)&gSendPool.first = 0u;
    *(volatile u32 *)&gSendPool.size = 0u;
    return (u32)&gSendPool;
}

int DWCs_EncodeHeader(TransportHeader *header, u16 type, int size)
{
  int result;

  result = strncpy(header->magic, gTransportMagic, 2);
  header->type = type;
  header->size = size;
  return result;
}

TransportConnection *DWCs_GetTransConnection(int aid)
{
  return &gTransport->connections[aid];
}

int DWCs_GetSendState(int aid)
{
  return gTransport->connections[aid].sendState;
}

int DWCs_GetRecvState(int aid)
{
  return gTransport->connections[aid].recvState;
}

/* How much can be sent to a player now, with 0x207 bytes kept back. */
int DWCs_GetOutgoingBufferFreeSize(int aid)
{
  void *connection;
  int size;

  connection = (void *)DWCi_GetGT2Connection(aid);
  size = target_0206c9cc(connection) - 0x207;
  if ( size <= 0 )
    return 0;
  return size;
}

/* To be called each frame while files are transferred by HTTP. */
int DWC_ProcessGHTTP(void)
{
  if ( DWCi_IsError() )
    return 0;
  target_0205a3c8();
  return 1;
}
