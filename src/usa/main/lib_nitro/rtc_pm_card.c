#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define RtcGetResultCallback_call target_0209cce0
#define RtcSendPxiCommand_call target_0209cd48

extern void SVC_WaitByLoop(u32 count);
extern void RtcWaitBusy(void);
extern u32 PM_SetBackLight(u32 screens, u32 on);
extern BOOL PM_SetLCDPower(BOOL on);
extern BOOL PM_GetLCDPower(void);
extern void OS_Terminate(void);
extern void PXI_Init(void);
extern void PXI_SetFifoRecvCallback(int tag, void *callback);
extern BOOL PXI_IsCallbackReady(int tag, int processor);
extern int PXI_SendWordByFifo(int tag, u32 data, BOOL error);
extern int RTC_GetDateAsync(void *date, void (*callback)(int, void *), void *arg);
extern int RTC_GetTimeAsync(void *time, void (*callback)(int, void *), void *arg);
extern int RTC_GetDateTimeAsync(void *date, void *time, void (*callback)(int, void *), void *arg);
extern void RtcCommonCallback();
extern BOOL CARD_IsEnabled(void);

#define PXI_RTC 5
#define PXI_ARM7 1

/* gRtcWork: the request to the clock that runs */
typedef struct RtcWork {
    u16 initialized;               /* 0x00 */
    u8 unused02[0x0A];
    s32 lock;                      /* 0x0C */
    void *callback;                /* 0x10 */
    void *buffers[2];              /* 0x14 */
    u8 unused1c[0x0C];
    s32 sequence;                  /* 0x28 */
    s32 result;                    /* 0x2C of a request that is waited for */
} RtcWork;
NITRO_FIELD(RtcWork, result, 0x2C);
extern RtcWork gRtcWork;

void RtcGetResultCallback_call(int result, void *arg);
BOOL RtcSendPxiCommand_call(u32 command);

/* Reads the date and the time at once. These three wait for the clock and
 * return 0 for success. */
int RTC_GetDateTime(void *date, void *time) {
    gRtcWork.result = RTC_GetDateTimeAsync(date, time, RtcGetResultCallback_call, NULL);
    if (gRtcWork.result == 0) {
        RtcWaitBusy();
    }
    return gRtcWork.result;
}

/* Orders to the clock; the ARM7 puts what it read into shared memory. */

BOOL RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand_call(0x12);
}

BOOL RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand_call(0x27);
}

#define PM_LCD_BOTH 2

/* Before the power-off: if the screens are off, switches both lights off and
 * the screens on. */
void PMi_LCDOnAvoidReset(void) {
    SVC_WaitByLoop(0x360000);
    if (PM_GetLCDPower() == TRUE) {
        return;
    }
    if (PM_SetBackLight(PM_LCD_BOTH, FALSE) != 0) {
        do {
            SVC_WaitByLoop(0xA3A47);
        } while (PM_SetBackLight(PM_LCD_BOTH, FALSE) != 0);
    }
    if (PM_SetLCDPower(TRUE)) {
        return;
    }
    do {
        SVC_WaitByLoop(10);
    } while (!PM_SetLCDPower(TRUE));
}

/* Sends an order to the ARM7's clock part. FALSE when it did not fit. */
BOOL RtcSendPxiCommand(u32 command) {
    if (PXI_SendWordByFifo(PXI_RTC, (command << 8) & 0x7F00, FALSE) >= 0) {
        return TRUE;
    }
    return FALSE;
}

int RTC_GetTime(void *time) {
    gRtcWork.result = RTC_GetTimeAsync(time, RtcGetResultCallback_call, NULL);
    if (gRtcWork.result == 0) {
        RtcWaitBusy();
    }
    return gRtcWork.result;
}

BOOL RTCi_ReadRawDateTimeAsync(void) {
    return RtcSendPxiCommand_call(0x10);
}

/* Stops the program if the card may not be used. */
void CARD_CheckEnabled(void) {
    if (CARD_IsEnabled()) {
        return;
    }
    OS_Terminate();
}

BOOL RTCi_ReadRawDateAsync(void) {
    return RtcSendPxiCommand_call(0x11);
}

/* Keeps the result for the function that waits for it. */
void RtcGetResultCallback(int result, void *arg) {
    gRtcWork.result = result;
}

/* Opens the line to the ARM7's clock part and waits for its side. */
void RTC_Init(void) {
    if (gRtcWork.initialized) {
        return;
    }
    gRtcWork.initialized = TRUE;
    gRtcWork.lock = FALSE;
    gRtcWork.callback = NULL;
    gRtcWork.sequence = 0;
    gRtcWork.buffers[0] = NULL;
    gRtcWork.buffers[1] = NULL;
    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_RTC, PXI_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_RTC, RtcCommonCallback);
}

int RTC_GetDate(void *date) {
    gRtcWork.result = RTC_GetDateAsync(date, RtcGetResultCallback_call, NULL);
    if (gRtcWork.result == 0) {
        RtcWaitBusy();
    }
    return gRtcWork.result;
}
