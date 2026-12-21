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
