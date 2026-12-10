/* The few NitroSDK OS/PXI/MI services the sound code uses, for a native
   single-threaded host. Compiled into each CPU's module separately. On the
   DS the two CPUs talk through the PXI FIFO; here a send is a direct call
   into the other module (see pxi_peer). */
#include <nitro/misc.h>
#include <nitro/os.h>
#include <nitro/pxi.h>
#include <string.h>

/* ---- interrupts: nothing runs concurrently, so these are no-ops ---- */
OSIntrMode OS_DisableInterrupts(void) { return 0; }
OSIntrMode OS_RestoreInterrupts(OSIntrMode m) { return m; }
OSIntrMode OS_EnableInterrupts(void) { return 0; }
void OS_SpinWait(u32 cycles) { (void)cycles; }
void OS_Terminate(void) { for (;;) {} }
#ifndef OS_Panic
void OS_Panic(const char *fmt, ...) { (void)fmt; for (;;) {} }
#endif
#ifndef OS_TPanic
void OS_TPanic(const char *fmt, ...) { (void)fmt; for (;;) {} }
#endif
#ifndef OS_Printf
void OS_Printf(const char *fmt, ...) { (void)fmt; }
#endif
#ifndef OS_TPrintf
void OS_TPrintf(const char *fmt, ...) { (void)fmt; }
#endif
#ifndef OS_PutString
void OS_PutString(const char *s) { (void)s; }
#endif

/* ---- time: the host advances this as audio is produced ---- */
u64 snd_host_ticks;  /* OS ticks: 33.513982 MHz / 64 */
OSTick OS_GetTick(void) { return snd_host_ticks; }

/* ---- message queues (FIFO of pointers) ---- */
void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount) {
    memset(mq, 0, sizeof *mq);
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
}
BOOL OS_SendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags) {
    (void)flags;
    if (mq->usedCount >= mq->msgCount) return FALSE;
    mq->msgArray[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    ++mq->usedCount;
    return TRUE;
}
BOOL OS_ReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags) {
    (void)flags;
    if (!mq->usedCount) return FALSE;
    if (msg) *msg = mq->msgArray[mq->firstIndex];
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    --mq->usedCount;
    return TRUE;
}

/* ---- mutexes and threads: single threaded ---- */
void OS_InitMutex(OSMutex *m) { memset(m, 0, sizeof *m); }
void OS_LockMutex(OSMutex *m) { (void)m; }
void OS_UnlockMutex(OSMutex *m) { (void)m; }
BOOL OS_TryLockMutex(OSMutex *m) { (void)m; return TRUE; }
void OS_SleepThread(OSThreadQueue *q) { (void)q; }
void OS_WakeupThread(OSThreadQueue *q) { (void)q; }

/* ---- alarms: the sound code only uses them for optional SND alarms ---- */
void OS_CreateAlarm(OSAlarm *a) { memset(a, 0, sizeof *a); }
void OS_SetAlarm(OSAlarm *a, OSTick t, OSAlarmHandler h, void *arg) { (void)a; (void)t; (void)h; (void)arg; }
void OS_SetPeriodicAlarm(OSAlarm *a, OSTick s, OSTick p, OSAlarmHandler h, void *arg) {
    (void)a; (void)s; (void)p; (void)h; (void)arg;
}
void OS_CancelAlarm(OSAlarm *a) { (void)a; }
BOOL OS_IsAlarmAvailable(void) { return TRUE; }

/* ---- memory helpers ---- */
void MIi_CpuCopy32(const void *src, void *dst, u32 size) { memmove(dst, src, size); }
void MIi_CpuCopy16(const void *src, void *dst, u32 size) { memmove(dst, src, size); }
void MIi_CpuCopy8(const void *src, void *dst, u32 size) { memmove(dst, src, size); }
void MIi_CpuClear32(u32 data, void *dst, u32 size) { u32 *p = dst; for (u32 i = 0; i < size / 4; ++i) p[i] = data; }
void MIi_CpuClear16(u16 data, void *dst, u32 size) { u16 *p = dst; for (u32 i = 0; i < size / 2; ++i) p[i] = data; }
void MIi_CpuClear8(u8 data, void *dst, u32 size) { memset(dst, data, size); }
void MIi_CpuClearFast(u32 data, void *dst, u32 size) { MIi_CpuClear32(data, dst, size); }
void MIi_CpuCopyFast(const void *src, void *dst, u32 size) { memmove(dst, src, size); }
void DC_FlushRange(const void *p, u32 n) { (void)p; (void)n; }
void DC_InvalidateRange(void *p, u32 n) { (void)p; (void)n; }
void DC_StoreRange(const void *p, u32 n) { (void)p; (void)n; }
void DC_FlushAll(void) {}

/* ---- PXI: direct calls to the other CPU's module ---- */
static PXIFifoCallback pxi_callbacks[32];
void (*pxi_peer)(u32 tag, u32 data);  /* set by the host */
void PXI_Init(void) {}
void PXI_SetFifoRecvCallback(int tag, PXIFifoCallback cb) { pxi_callbacks[tag & 31] = cb; }
BOOL PXI_IsCallbackReady(int tag, PXIProc proc) { (void)tag; (void)proc; return TRUE; }
int PXI_SendWordByFifo(int tag, u32 data, BOOL err) {
    (void)err;
    if (pxi_peer) pxi_peer((u32)tag, data);
    return 0;
}
void pxi_receive(u32 tag, u32 data) {
    if (pxi_callbacks[tag & 31]) pxi_callbacks[tag & 31]((PXIFifoTag)tag, data, FALSE);
}
