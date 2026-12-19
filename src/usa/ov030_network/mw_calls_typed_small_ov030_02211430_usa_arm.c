/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Abort ov030_02211430_usa_call
#define DWCi_Http_InitCpsSocket ov030_02211504_usa_call
#define DWCi_Http_CPSCallback ov030_02211d58_usa_body
#define DWC_Http_GetRawResult ov030_02212498_usa_call
#define DWC_Netcheck_GetError ov030_022127a0_usa_call
#define DWC_Netcheck_GetReturnCode ov030_022127e0_usa_body
#define DWCi_Netcheck_StartThread ov030_022127f8_usa_call
#define DWC_BACKUPlCheckSsid ov030_02214744_usa_body
#define DWCi_BACKUPlGetWifi ov030_02214f1c_usa
#define DWCi_GetAllocateHeader ov030_02215b84_usa
#define DWCi_SetAllocateHeader ov030_02215b8c_usa
#define DWCi_GetAllocateSize ov030_02215ba4_usa_call
#define DWC_Free ov030_02215c0c_usa_call
#define DWC_SVLProcess ov030_022166dc_usa_call
#define DWC_NdSetAttr ov030_02216b88_usa_call
#define DWC_NdGetFileListNumAsync ov030_02216bbc_usa_call
#define DWC_NdGetFileListAsync ov030_02216be0_usa_call
#define DWC_NdGetFileAsync ov030_02216c28_usa_call
#define DWC_NdCancelAsync ov030_02216c60_usa_call
#define DWC_NdGetProgress ov030_02216c7c_usa_call
#define DWC_SetCommonKeyValueString ov030_02216ca8_usa_call
#define DWC_AddCommonKeyValueString ov030_02216ce0_usa_call
#define DWCi_WStrLen ov030_02216f3c_usa_body
#define DWC_GetMyAID ov030_022177f4_usa_call
#define gNetcheck target_02252768
#define DWCi_IsError target_02215b50
#define strlen target_020ab40c
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define MI_CpuFill8 target_0209561c
#define gDwcControl target_02252874
#define CPS_SocRegister target_0207df38
#define OS_SNPrintf target_02092cfc
#define OS_CreateThread target_02093140
#define OS_JoinThread target_020933e0
#define OS_IsThreadTerminated target_02093410
#define OS_WakeupThreadDirect target_020934dc
#define strcpy target_020ab428
#define strchr target_020ab6b8
#define DWC_Http_GetResult target_022123ec
#define DWC_Svl_Cleanup target_02213a8c
#define DWC_Svl_Process target_02213d40
#define DWCi_NdSetAttr target_02248e94
#define DWCi_NdCancelAsync target_0224944c
#define DWCi_NdGetFileListNumAsync target_02249d9c
#define DWCi_NdGetFileListAsync target_02249e18
#define DWCi_NdGetFileAsync target_0224a0dc
#define DWCi_NdGetProgress target_0224a2a0
#define DWCi_Netcheck_Thread target_02212880
#define gMemFunc target_02252848
#define gBackupWifi target_02252808
#define gKeyValueFormat target_02250814
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_DWCi_GetAllocateHeader target_02215b84
#define Call_DWC_SetCommonKeyValueString target_02216ca8

typedef struct CpsSocket {     /* the fields that DWC sets */
    u32 unused_00[15];
    u32 recvSize;              /* 0x3C */
    char *recvBuffer;
    u32 unused_44;
    u32 sendSize;              /* 0x48 */
    char *sendBuffer;
} CpsSocket;

typedef struct AllocHeader {   /* before each block of DWC_Alloc */
    u32 magic;                 /* "MCWD" */
    s32 size;
    u32 unused_08[6];
} AllocHeader;

typedef struct MemFunc {
    int (*release)(int name, AllocHeader *memory, int size);
    void *(*alloc)();
} MemFunc;

extern int CPS_SocRegister();
extern int OS_SNPrintf();
extern int OS_CreateThread();
extern int OS_JoinThread();
extern int OS_IsThreadTerminated();
extern int OS_WakeupThreadDirect();
extern int OS_LockMutex();
extern int OS_UnlockMutex();
extern int MI_CpuFill8();
extern int strlen();
extern int strcpy();
extern int strchr();
extern int DWC_Http_GetResult();
extern int DWC_Svl_Cleanup();
extern int DWC_Svl_Process();
extern int DWCi_IsError();
extern AllocHeader *Call_DWCi_GetAllocateHeader();
extern int Call_DWC_SetCommonKeyValueString();
extern int DWCi_NdSetAttr();
extern int DWCi_NdCancelAsync();
extern int DWCi_NdGetFileListNumAsync();
extern int DWCi_NdGetFileListAsync();
extern int DWCi_NdGetFileAsync();
extern int DWCi_NdGetProgress();
extern void DWCi_Netcheck_Thread();
extern Netcheck gNetcheck;
extern MemFunc gMemFunc;
extern DwcControl *gDwcControl;
extern u8 gBackupWifi[];
extern char gKeyValueFormat[];

/* Tells the request's thread to stop, and waits for it. */
int DWC_Http_Abort(HttpWork *http)
{
  int result;

  result = http->ready;
  if ( result == 255 )
  {
    OS_LockMutex(http->abortMutex);
    http->aborted = 1;
    OS_UnlockMutex(http->abortMutex);
    result = THREAD_ID(http->thread);
    if ( result != 0 )
      return OS_JoinThread(http->thread);
  }
  return result;
}

/* Gives the socket its two buffers. */
int DWCi_Http_InitCpsSocket(HttpWork *http)
{
  int sendSize;
#define SOCKET ((CpsSocket *)http->socket)

  MI_CpuFill8(http->socket, 0, 100);
  SOCKET->recvSize = HTTP_LOW_RECV_SIZE;
  sendSize = HTTP_LOW_SEND_SIZE;
  SOCKET->recvBuffer = http->lowRecvBuffer;
  SOCKET->sendSize = sendSize;
  SOCKET->sendBuffer = http->lowSendBuffer;
  return CPS_SocRegister(http->socket);
}

/* SSL's certificate check: an unknown authority (bit 15) is accepted. */
unsigned int DWCi_Http_CPSCallback(unsigned int errors)
{
  if ( (errors & 0x8000) != 0 )
    errors &= ~0x8000u;
  return errors;
}

/* Copies a field of the answer as it came; 0 if it is missing or too long. */
int DWC_Http_GetRawResult(HttpWork *http, const char *name, char *out, int outSize)
{
  int value;

  value = DWC_Http_GetResult(http, name);
  if ( value == 0 )
    return 0;
  if ( strlen() >= outSize )
    return 0;
  strcpy(out, value);
  return 1;
}

/* 0 while the connection test runs, 11 when the internet was reached. */
int DWC_Netcheck_GetError(void)
{
  int error;

  OS_LockMutex(gNetcheck.work->mutex);
  error = gNetcheck.work->error;
  OS_UnlockMutex(gNetcheck.work->mutex);
  return error;
}

s32 DWC_Netcheck_GetReturnCode(void)
{
    NetcheckWork *work = gNetcheck.work;
    s32 code = work->returnCode;
    return code;
}

int DWCi_Netcheck_StartThread(void)
{
  int result;

  if ( THREAD_ID(gNetcheck.work->thread) == 0
    || (result = OS_IsThreadTerminated(gNetcheck.work->thread)) != 0 )
  {
    OS_CreateThread(
      gNetcheck.work->thread,
      DWCi_Netcheck_Thread,
      gNetcheck.work,
      gNetcheck.work->stack + sizeof(gNetcheck.work->stack),
      4096,
      16);
    return OS_WakeupThreadDirect(gNetcheck.work->thread);
  }
  return result;
}

/* Whether an SSID has any byte that is not 0. */
int DWC_BACKUPlCheckSsid(const u8 *ssid)
{
  int i;

  for ( i = 0; i < 32; ++i )
  {
    if ( ssid[i] != 0 )
      return 1;
  }
  return 0;
}

/* The copy of the DS's connection settings. */
u8 *DWCi_BACKUPlGetWifi(void)
{
    return gBackupWifi;
}

AllocHeader *DWCi_GetAllocateHeader(u8 *memory)
{
    return (AllocHeader *)(memory - sizeof(AllocHeader));
}

/* Fills in the header of a new block; returns the memory behind it. */
u8 *DWCi_SetAllocateHeader(AllocHeader *header, s32 size)
{
    header->magic = 'DWCM';
    header->size = size;
    return (u8 *)header + sizeof(AllocHeader);
}

s32 DWCi_GetAllocateSize(void *memory)
{
  return Call_DWCi_GetAllocateHeader(memory)->size;
}

/* Gives memory back to the game; the name says what it was used for. */
int DWC_Free(int name, void *memory)
{
  int savedName;
  AllocHeader *header;

  savedName = name;
  if ( memory != 0 )
  {
    header = Call_DWCi_GetAllocateHeader(memory);
    return gMemFunc.release(savedName, header, header->size + 32);
  }
  return name;
}

/* Runs the token request; its work is freed when it has ended. */
int DWC_SVLProcess(void)
{
  int state;

  state = DWC_Svl_Process();
  if ( (unsigned int)(state - SVL_STATE_DONE) <= 2 )
    DWC_Svl_Cleanup();
  return state;
}

/* The download library (ND), refused while DWC is in error. */

int DWC_NdSetAttr(const char *attr1, const char *attr2, const char *attr3)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return DWCi_NdSetAttr(attr1, attr2, attr3);
}

int DWC_NdGetFileListNumAsync(int *entries)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return DWCi_NdGetFileListNumAsync(entries);
}

/* Gets `count` entries, 176 bytes each, of the file list from `offset` on. */
int DWC_NdGetFileListAsync(void *fileInfo, int offset, int count)
{
  if ( DWCi_IsError() )
    return 0;
  MI_CpuFill8(fileInfo, 0, 176 * count);
  return DWCi_NdGetFileListAsync(fileInfo, offset, count);
}

int DWC_NdGetFileAsync(void *fileInfo, char *buffer, int size)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return DWCi_NdGetFileAsync(fileInfo, buffer, size, 0);
}

int DWC_NdCancelAsync(void)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return DWCi_NdCancelAsync();
}

int DWC_NdGetProgress(u32 *received, u32 *total)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return DWCi_NdGetProgress(received, total);
}

/* Writes a separator, the key, the separator again and the value; returns
 * the length of the string. */
int DWC_SetCommonKeyValueString(const char *key, const char *value, char *out, int separator)
{
  OS_SNPrintf(out, 4096, gKeyValueFormat, separator, key, separator, value);
  return strlen(out);
}

int DWC_AddCommonKeyValueString(const char *key, const char *value, char *string, int separator)
{
  int end;

  end = strchr(string, 0);
  Call_DWC_SetCommonKeyValueString(key, value, end, separator);
  return strlen(string);
}

int DWCi_WStrLen(const u16 *string)
{
  int length;

  length = 0;
  if ( *string != 0 )
  {
    do
      ++length;
    while ( string[length] != 0 );
  }
  return length;
}

/* This DS's number among the connected ones. */
int DWC_GetMyAID(void)
{
  if ( gDwcControl != 0 )
    return gDwcControl->aid;
  else
    return 0;
}
