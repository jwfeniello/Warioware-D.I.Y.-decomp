/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitRtcCommand_c66c main_0209c6e8_usa_m2c
#define SendCommand12 main_0209cd28_usa_m2c
#define SendCommand27 main_0209cd38_usa_m2c
#define WaitForFsSyncCompletion main_0209c420_usa_m2c
#define SendPxiCommand5 main_0209cd48_usa_m2c
#define RTC_GetTime main_0209c634_usa_m2c
#define SendCommand10 main_0209cd08_usa_m2c
#define CARD_CheckEnabled main_0209d3b4_usa_m2c
#define SendCommand11 main_0209cd18_usa_m2c
#define SetGlobalField2C main_0209cce0_usa_m2c
#define RTC_Init main_0209c4ac_usa_m2c
#define RTC_GetDate main_0209c588_usa_m2c
#define SVC_WaitByLoop target_02094bdc
#define WaitWhileBusy_0209ccf0 target_0209ccf0
#define PM_SetBackLight target_0209bb10
#define PM_SetLCDPower target_0209c234
#define HaltForever target_02094ec0
#define TailCall_02097064 target_02097058
#define PXI_SetFifoRecvCallback target_02097164
#define RTC_GetDateAsync target_0209c518
#define RTC_GetTimeAsync target_0209c5c0
#define RTC_GetDateTimeAsync target_0209c66c
#define CARD_IsEnabled target_0209d3a4
#define PXI_IsCallbackReady target_020971b0
#define PXI_SendWordByFifo target_020971d4
#define PM_GetLCDPower target_0209c254
#define RtcCommonCallback target_0209c720
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SVC_WaitByLoop();
 HaltForever();
 TailCall_02097064();
 PXI_SetFifoRecvCallback();
 WaitWhileBusy_0209ccf0();
 target_0209cd48();
extern M2C_UNK target_021d66f8;
extern s32 RTC_GetDateAsync();
extern s32 RTC_GetTimeAsync();
extern s32 RTC_GetDateTimeAsync();
extern s32 CARD_IsEnabled();
s32 PXI_IsCallbackReady();
s32 PXI_SendWordByFifo();
s32 PM_SetBackLight();
s32 PM_SetLCDPower();
s32 PM_GetLCDPower();
void RtcCommonCallback();
void target_0209cce0();

s32 WaitRtcCommand_c66c(s32 arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = RTC_GetDateTimeAsync(arg0, arg1, target_0209cce0, 0);
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = temp_r0;
    if (temp_r0 == 0) {
        WaitWhileBusy_0209ccf0();
    }
    return M2C_FIELD(&target_021d66f8, s32 *, 0x2C);
}

void SendCommand12(void) {
    target_0209cd48(0x12);
}

void SendCommand27(void) {
    target_0209cd48(0x27);
}

void WaitForFsSyncCompletion(void) {
    SVC_WaitByLoop(0x360000);
    if (PM_GetLCDPower() == 1) {
        return;
    }
    if (PM_SetBackLight(2, 0) != 0) {
        do {
            SVC_WaitByLoop(0xA3A47);
        } while (PM_SetBackLight(2, 0) != 0);
    }
    if (PM_SetLCDPower(1) != 0) {
        return;
    }
    do {
        SVC_WaitByLoop(0xA);
    } while (PM_SetLCDPower(1) == 0);
}

s32 SendPxiCommand5(s32 arg0) {
    if (PXI_SendWordByFifo(5, (arg0 << 8) & 0x7F00, 0) >= 0) {
        return 1;
    }
    return 0;
}

s32 RTC_GetTime(s32 arg0) {
    s32 temp_r0;

    temp_r0 = RTC_GetTimeAsync(arg0, target_0209cce0, 0);
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = temp_r0;
    if (temp_r0 == 0) {
        WaitWhileBusy_0209ccf0();
    }
    return M2C_FIELD(&target_021d66f8, s32 *, 0x2C);
}

void SendCommand10(void) {
    target_0209cd48(0x10);
}

void CARD_CheckEnabled(void) {
    if (CARD_IsEnabled() != 0) {
        return;
    }
    HaltForever();
}

void SendCommand11(void) {
    target_0209cd48(0x11);
}

void SetGlobalField2C(s32 arg0) {
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = arg0;
}

void RTC_Init(void) {
    if (M2C_FIELD(&target_021d66f8, u16 *, 0) != 0) {
        return;
    }
    M2C_FIELD(&target_021d66f8, u16 *, 0) = 1U;
    M2C_FIELD(&target_021d66f8, s32 *, 0xC) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x10) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x28) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x14) = 0;
    M2C_FIELD(&target_021d66f8, s32 *, 0x18) = 0;
    TailCall_02097064();
    do {

    } while (PXI_IsCallbackReady(5, 1) == 0);
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}

s32 RTC_GetDate(s32 arg0) {
    s32 temp_r0;

    temp_r0 = RTC_GetDateAsync(arg0, target_0209cce0, 0);
    M2C_FIELD(&target_021d66f8, s32 *, 0x2C) = temp_r0;
    if (temp_r0 == 0) {
        WaitWhileBusy_0209ccf0();
    }
    return M2C_FIELD(&target_021d66f8, s32 *, 0x2C);
}

