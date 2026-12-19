/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_Thread ov030_02211658_usa_HttpThread
#define CPS_SocRelease target_0207e024
#define CPS_SocUnRegister target_0207df4c
#define OS_GetTick target_02094654
#define DWCi_Http_Yield target_0221148c
#define CPS_SocConsume target_0207e444
#define CPS_TcpShutdown target_0207e1bc
#define CPS_TcpClose target_0207e1f8
#define DWCi_Http_CPSCallback target_02211d58
#define DWCi_Http_Thread_data_0224f488 target_0224f488
#define gCpsMyIp target_021cdb94
#define DWCi_Http_InitCpsSocket target_02211504
#define DWCi_Http_Resolve target_0221155c
#define CPS_SocUse target_0207dff0
#define MI_CpuFill8 target_0209561c
#define CPS_SetRootCa target_0207fee0
#define CPS_SetSsl target_02082be8
#define CPS_SocBind target_0207df90
#define CPS_TcpConnect target_0207e12c
#define strlen target_020ab40c
#define CPS_SocWrite target_0207e858
#define CPS_SocFlush target_0207e960
#define CPS_SocGetLength target_0207e8f0
#define CPS_SocRead target_0207e350
#define MI_CpuCopy8 target_020956d8
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define DWCi_Http_CheckHeaderReceived target_02211570
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern u8 DWCi_Http_CPSCallback[], DWCi_Http_Thread_data_0224f488[];
extern int gCpsMyIp;    /* of the socket library; 0: closed by the other side */
void DWCi_Http_InitCpsSocket(HttpWork *);
int DWCi_Http_Resolve(HttpWork *);
void CPS_SocUse();
void MI_CpuFill8(u8 *, int, int);
void CPS_SetRootCa(u8 *, int);
void CPS_SetSsl(int);
void CPS_SocBind(int, int, int);
int CPS_TcpConnect();
void CPS_SocRelease();
void CPS_SocUnRegister();        /* ends the socket's use by this thread */
int strlen(char *);
int CPS_SocWrite(char *, int);   /* sends text */
void CPS_SocFlush();        /* sends what is left in the buffer */
int DWCi_Http_Yield(HttpWork *);
u64 OS_GetTick();
int CPS_SocGetLength();         /* bytes received, negative: end */
char *CPS_SocRead(int *);
void MI_CpuCopy8(char *, char *, int);
void OS_LockMutex(u8 *);
void OS_UnlockMutex(u8 *);
int DWCi_Http_CheckHeaderReceived(HttpWork *);
void CPS_SocConsume(unsigned);
u64 UnsignedLongLongDivide(u64, u64);
void CPS_TcpShutdown();
void CPS_TcpClose();
}

/* Fields of the socket library's structures that DWC sets. */
#define SOCKET_SSL(socket) (*(u8 **)((socket) + 12))
#define SSL_HOST(ssl) (*(char **)((ssl) + 0x800))
#define SSL_CHECK_CALLBACK(ssl) (*(u8 **)((ssl) + 0x810))

/* The thread of a request: connects, sends it and reads the answer until
 * the length it names, the end of the connection, a full buffer, the time
 * limit or an abort. http->error says how it ended. */
extern "C" void DWCi_Http_Thread(HttpWork *http) {
  u8 *socket = http->socket, *ssl = http->ssl;
  HttpBuffer *response = &http->response;
  int timeout = http->param.timeout;
  int headerDone = 0;
  if (timeout <= 0)
    timeout = 60000;
  DWCi_Http_InitCpsSocket(http);
  int address = DWCi_Http_Resolve(http);
  if (!address) {
    http->error = HTTP_ERROR_RESOLVE;
    return;
  }
  http->address = address;
  CPS_SocUse();
  if (http->isHttps == 1) {
    MI_CpuFill8(ssl, 0, 0x830);
    SSL_CHECK_CALLBACK(ssl) = DWCi_Http_CPSCallback;
    SSL_HOST(ssl) = http->host;
    SOCKET_SSL(socket) = ssl;
    CPS_SetRootCa(DWCi_Http_Thread_data_0224f488, 12);
    CPS_SetSsl(1);
  }
  CPS_SocBind(0, http->port, address);
  if (CPS_TcpConnect()) {
    http->error = HTTP_ERROR_CONNECT;
    CPS_SocRelease();
    CPS_SocUnRegister();
    return;
  }
  char *request = http->request.base;
  int count = CPS_SocWrite(request, strlen(request));
  if (count <= 0) {
    http->error = HTTP_ERROR_SOCKET;
    goto fail;
  }
  CPS_SocFlush();
  if (!DWCi_Http_Yield(http)) {
    http->error = HTTP_ERROR_ABORTED;
    goto fail;
  }
  {
    response->pos = response->base;
    response->end = response->base + response->capacity;
    u64 lastTick = OS_GetTick();
    for (;;) {
      if (!gCpsMyIp) {
        http->error = HTTP_ERROR_SOCKET;
        goto fail;
      }
      count = CPS_SocGetLength();
      if (count < 0)
        break;
      if (count > 0) {
        lastTick = OS_GetTick();
        char *data = CPS_SocRead(&count);
        if (!data)
          break;
        int length = count, room = response->end - 1 - response->pos;
        if (length >= room)
          length = room;
        MI_CpuCopy8(data, response->pos, length);
        response->pos += length;
        *response->pos = 0;
        if (headerDone == 1) {
          OS_LockMutex(http->countMutex);
          http->received += length;
          OS_UnlockMutex(http->countMutex);
        } else
          headerDone = DWCi_Http_CheckHeaderReceived(http);
        if ((unsigned)count > (unsigned)length) {
          CPS_SocConsume(count);
          break;
        }
        CPS_SocConsume(length);
      }
      if (http->contentLength >= 0 && http->received >= http->contentLength)
        break;
      if (UnsignedLongLongDivide((OS_GetTick() - lastTick) << 6, DWC_TICKS_PER_MS) > (u64)timeout) {
        http->error = HTTP_ERROR_TIMEOUT;
        goto fail;
      }
      if (!DWCi_Http_Yield(http)) {
        http->error = HTTP_ERROR_ABORTED;
        goto fail;
      }
    }
  }
  CPS_TcpShutdown();
  CPS_TcpClose();
  CPS_SocRelease();
  CPS_SocUnRegister();
  http->error = HTTP_FINISHED;
  return;
fail:
  CPS_TcpShutdown();
  CPS_TcpClose();
  CPS_SocRelease();
  CPS_SocUnRegister();
}
