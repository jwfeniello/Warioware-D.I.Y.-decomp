/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_Thread ov030_02211658_usa_HttpThread
#define CPS_SocRelease target_0207e024
#define OS_GetTick target_02094654
#define DWCi_Http_Yield target_0221148c
#define CPS_SocConsume target_0207e444
#define CPS_TcpShutdown target_0207e1bc
#define CPS_TcpClose target_0207e1f8
#define DWCi_Http_CPSCallback target_02211d58
#define DWCi_Http_Thread_data_0224f488 target_0224f488
#define DWCi_Http_InitCpsSocket target_02211504
#define DWCi_Http_Resolve target_0221155c
#define CPS_SocUse target_0207dff0
#define MI_CpuFill8 target_0209561c
#define CPS_SetRootCa target_0207fee0
#define CPS_SetSsl target_02082be8
#define CPS_SocBind target_0207df90
#define CPS_TcpConnect target_0207e12c
#define Strlen_020ab40c target_020ab40c
#define CPS_SocRead target_0207e350
#define MemCopyAsm target_020956d8
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define DWCi_Http_CheckHeaderReceived target_02211570
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
struct Buffer {
  u8 *base, *pos, *end;
  int capacity;
};
extern "C" {
extern u8 DWCi_Http_CPSCallback[], DWCi_Http_Thread_data_0224f488[];
extern int target_021cdb94;
void DWCi_Http_InitCpsSocket(u8 *);
int DWCi_Http_Resolve(u8 *);
void CPS_SocUse();
void MI_CpuFill8(u8 *, int, int);
void CPS_SetRootCa(u8 *, int);
void CPS_SetSsl(int);
void CPS_SocBind(int, int, int);
int CPS_TcpConnect();
void CPS_SocRelease();
void target_0207df4c();
int Strlen_020ab40c(u8 *);
int target_0207e858(u8 *, int);
void target_0207e960();
int DWCi_Http_Yield(u8 *);
u64 OS_GetTick();
int target_0207e8f0();
u8 *CPS_SocRead(int *);
void MemCopyAsm(u8 *, u8 *, int);
void OS_LockMutex(u8 *);
void OS_UnlockMutex(u8 *);
int DWCi_Http_CheckHeaderReceived(u8 *);
void CPS_SocConsume(unsigned);
u64 UnsignedLongLongDivide(u64, u64);
void CPS_TcpShutdown();
void CPS_TcpClose();
}
extern "C" void DWCi_Http_Thread(u8 *s) {
  u8 *socket = s + 0x1138, *ssl = s + 0x119c;
  Buffer *buf = (Buffer *)(s + 0x1a08);
  int timeout = (*(int *)(s + 0x101c));
  int headers = 0;
  if (timeout <= 0)
    timeout = 60000;
  DWCi_Http_InitCpsSocket(s);
  int addr = DWCi_Http_Resolve(s);
  if (!addr) {
    (*(int *)(s + 0x1020)) = 2;
    return;
  }
  (*(int *)(s + 0x112c)) = addr;
  CPS_SocUse();
  if ((*(int *)(s + 0x1130)) == 1) {
    MI_CpuFill8(ssl, 0, 0x830);
    *(u8 **)(ssl + 0x810) = DWCi_Http_CPSCallback;
    *(int *)(ssl + 0x800) = (*(int *)(s + 0x1124));
    *(u8 **)(socket + 12) = ssl;
    CPS_SetRootCa(DWCi_Http_Thread_data_0224f488, 12);
    CPS_SetSsl(1);
  }
  CPS_SocBind(0, *(unsigned short *)(s + 0x1134), addr);
  if (CPS_TcpConnect()) {
    (*(int *)(s + 0x1020)) = 3;
    CPS_SocRelease();
    target_0207df4c();
    return;
  }
  u8 *send = *(u8 **)(s + 0x19f8);
  int count = target_0207e858(send, Strlen_020ab40c(send));
  if (count <= 0) {
    (*(int *)(s + 0x1020)) = 5;
    goto fail;
  }
  target_0207e960();
  if (!DWCi_Http_Yield(s)) {
    (*(int *)(s + 0x1020)) = 7;
    goto fail;
  }
  {
    buf->pos = buf->base;
    buf->end = buf->base + buf->capacity;
    u64 tick = OS_GetTick();
    for (;;) {
      if (!target_021cdb94) {
        (*(int *)(s + 0x1020)) = 5;
        goto fail;
      }
      count = target_0207e8f0();
      if (count < 0)
        break;
      if (count > 0) {
        tick = OS_GetTick();
        u8 *data = CPS_SocRead(&count);
        if (!data)
          break;
        int length = count, remaining = buf->end - 1 - buf->pos;
        if (length >= remaining)
          length = remaining;
        MemCopyAsm(data, buf->pos, length);
        buf->pos += length;
        *buf->pos = 0;
        if (headers == 1) {
          OS_LockMutex(s + 0x1a18);
          (*(int *)(s + 0x1a34)) += length;
          OS_UnlockMutex(s + 0x1a18);
        } else
          headers = DWCi_Http_CheckHeaderReceived(s);
        if ((unsigned)count > (unsigned)length) {
          CPS_SocConsume(count);
          break;
        }
        CPS_SocConsume(length);
      }
      if ((*(int *)(s + 0x1a30)) >= 0 &&
          (*(int *)(s + 0x1a34)) >= (*(int *)(s + 0x1a30)))
        break;
      if (UnsignedLongLongDivide((OS_GetTick() - tick) << 6, 0x82ea) >
          (u64)timeout) {
        (*(int *)(s + 0x1020)) = 6;
        goto fail;
      }
      if (!DWCi_Http_Yield(s)) {
        (*(int *)(s + 0x1020)) = 7;
        goto fail;
      }
    }
  }
  CPS_TcpShutdown();
  CPS_TcpClose();
  CPS_SocRelease();
  target_0207df4c();
  (*(int *)(s + 0x1020)) = 8;
  return;
fail:
  CPS_TcpShutdown();
  CPS_TcpClose();
  CPS_SocRelease();
  target_0207df4c();
}
