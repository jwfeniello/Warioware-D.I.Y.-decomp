/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Wireless_HandleChannelStateResponse main_020207e4_usa_m2c
#define OnChannelEventState5F main_02020890_usa_m2c
#define MemClearWrapper main_02020b8c_usa_m2c
#define Wireless_OnChannelEventState5E main_02020790_usa_m2c
#define CallClearField30Flags main_02020a1c_usa_m2c
#define CallClearFields38To40 main_02020a48_usa_m2c
#define FinishPendingOperationChecked main_02020d3c_usa_m2c
#define OnChannelEventState5E main_020207ac_usa_m2c
#define MarkOperationStarted main_02020d9c_usa_m2c
#define ConstructTransferWorker main_02020e00_usa_m2c
#define Wireless_OnChannelEventState5F main_02020874_usa_m2c
#define InitByteFlags target_02020c78
#define FlagChannelEventMatch target_0201eef0
#define FlagChannelEventPending target_0201ef1c
#define RequestChannelState target_0201ef74
#define ClearFields38To40 target_02018850
#define ClearField30Flags target_02018b8c
#define HandleChannelStateResponse target_02020800
#define InitWideStringNameEntry target_02020b98
#define InitWorkerStorageSlots target_02022f34
#define ClearWorkerSlots target_02023c3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 ClearFields38To40();
 ClearField30Flags();
 FlagChannelEventMatch();
 FlagChannelEventPending();
 RequestChannelState();
 target_020207ac();
 HandleChannelStateResponse();
 target_02020890();
 target_02020b8c();
 InitWideStringNameEntry();
 InitByteFlags();
 InitWorkerStorageSlots();
 ClearWorkerSlots();
extern void *target_021a2b34;

void Wireless_HandleChannelStateResponse(void *arg0) {
    HandleChannelStateResponse(target_021a2b34, arg0);
}

void OnChannelEventState5F(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void MemClearWrapper(void) {
    target_02020b8c();
}

void Wireless_OnChannelEventState5E(void *arg0) {
    target_020207ac(target_021a2b34, arg0);
}

void CallClearField30Flags(void) {
    ClearField30Flags();
}

void CallClearFields38To40(void) {
    ClearFields38To40();
}

void FinishPendingOperationChecked(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) != 0) {
        target_02020b8c(0x1C4);
    }
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        target_02020b8c(0x1C5);
    }
    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020b8c(0x1C6);
    }
    M2C_FIELD(arg0, u8 *, 1) = 0U;
    M2C_FIELD(arg0, s8 *, 2) = 1;
}

void OnChannelEventState5E(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void MarkOperationStarted(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 2) != 0) {
        target_02020b8c(0x1CD);
    }
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        target_02020b8c(0x1CE);
    }
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        target_02020b8c(0x1CF);
    }
    M2C_FIELD(arg0, u8 *, 3) = 0U;
    M2C_FIELD(arg0, s8 *, 4) = 1;
}

u8 * ConstructTransferWorker(u8 *arg0) {
    M2C_FIELD(arg0, u8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    InitWideStringNameEntry(arg0 + 8);
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s8 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xF84) = 0;
    M2C_FIELD(arg0, s32 *, 0xF88) = 0;
    M2C_FIELD(arg0, s8 *, 0xF8C) = 0;
    M2C_FIELD(arg0, s8 *, 0xF8D) = 0;
    M2C_FIELD(arg0, s8 *, 0xF8E) = 0;
    M2C_FIELD(arg0, s8 *, 0xF8F) = 0;
    M2C_FIELD(arg0, s32 *, 0xF90) = 0;
    M2C_FIELD(arg0, s32 *, 0xF94) = 0;
    M2C_FIELD(arg0, s32 *, 0xF98) = 0;
    InitByteFlags(arg0 + 0xFBC);
    InitByteFlags(arg0 + 0xFC1);
    InitByteFlags(arg0 + 0xFEA);
    M2C_FIELD(arg0, s8 *, 0x3110) = 0;
    M2C_FIELD(arg0, s8 *, 0x3111) = 1;
    M2C_FIELD(arg0, s8 *, 0x3112) = 0;
    M2C_FIELD(arg0, s8 *, 0x3113) = 0;
    M2C_FIELD(arg0, s8 *, 0x3114) = 0;
    M2C_FIELD(arg0, s8 *, 0x3115) = 0;
    M2C_FIELD(arg0, s8 *, 0x3116) = 0;
    M2C_FIELD(arg0, s8 *, 0x3117) = 0;
    M2C_FIELD(arg0, s32 *, 0x3124) = 0;
    M2C_FIELD(arg0, s32 *, 0x3128) = 0;
    M2C_FIELD(arg0, s8 *, 0x312C) = 0;
    M2C_FIELD(arg0, s8 *, 0x312D) = 0;
    M2C_FIELD(arg0, s32 *, 0x313C) = 0;
    M2C_FIELD(arg0, s8 *, 0x3140) = 0;
    M2C_FIELD(arg0, s32 *, 0x3144) = 0;
    M2C_FIELD(arg0, s8 *, 0x3148) = 0;
    M2C_FIELD(arg0, s8 *, 0x3149) = 0;
    M2C_FIELD(arg0, s8 *, 0x314A) = 0;
    M2C_FIELD(arg0, s8 *, 0x314B) = 0;
    M2C_FIELD(arg0, s8 *, 0x314C) = 0;
    M2C_FIELD(arg0, s8 *, 0x314D) = 0;
    M2C_FIELD(arg0, s32 *, 0x3150) = 0;
    M2C_FIELD(arg0, s32 *, 0x3154) = 0;
    M2C_FIELD(arg0, s32 *, 0x3158) = 0;
    M2C_FIELD(arg0, s8 *, 0x315C) = 0;
    M2C_FIELD(arg0, s8 *, 0x315D) = 0;
    M2C_FIELD(arg0, s32 *, 0x3160) = 0;
    M2C_FIELD(arg0, s32 *, 0x3164) = 0;
    M2C_FIELD(arg0, s32 *, 0x3168) = 0;
    M2C_FIELD(arg0, s8 *, 0x316C) = 0;
    M2C_FIELD(arg0, s32 *, 0x3170) = 0;
    M2C_FIELD(arg0, s32 *, 0x3174) = 0;
    M2C_FIELD(arg0, s32 *, 0x3178) = 0;
    M2C_FIELD(arg0, s8 *, 0x317C) = 0;
    M2C_FIELD(arg0, s8 *, 0x317D) = 0;
    M2C_FIELD(arg0, s8 *, 0x317E) = 0;
    M2C_FIELD(arg0, s32 *, 0x3180) = 0;
    M2C_FIELD(arg0, s8 *, 0x31A0) = 0;
    M2C_FIELD(arg0, s8 *, 0x31A1) = 0;
    M2C_FIELD(arg0, s8 *, 0x31A2) = 0;
    M2C_FIELD(arg0, s32 *, 0x31A4) = 0;
    M2C_FIELD(arg0, s8 *, 0x31A8) = 0;
    M2C_FIELD(arg0, s8 *, 0x31A9) = 0;
    M2C_FIELD(arg0, s8 *, 0x31AA) = 1;
    M2C_FIELD(arg0, s8 *, 0x31AB) = 0;
    M2C_FIELD(arg0, s8 *, 0x31AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x31B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x31B4) = 0;
    M2C_FIELD(arg0, s8 *, 0x31B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x31BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x31C0) = 0;
    M2C_FIELD(arg0, s8 *, 0x31C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x31C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x31CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x31D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x31D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x31D8) = 0;
    M2C_FIELD(arg0, s8 *, 0x31DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x31E0) = 0;
    M2C_FIELD(arg0, s8 *, 0x31E4) = 0;
    M2C_FIELD(arg0, s8 *, 0x31E5) = 1;
    M2C_FIELD(arg0, s8 *, 0x31E6) = 0;
    M2C_FIELD(arg0, s8 *, 0x31E7) = 0;
    M2C_FIELD(arg0, s32 *, 0x31E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x31EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x31F0) = 0;
    M2C_FIELD(arg0, s8 *, 0x31F4) = 0;
    M2C_FIELD(arg0, s8 *, 0x31F5) = 1;
    M2C_FIELD(arg0, s8 *, 0x31F6) = 0;
    M2C_FIELD(arg0, s8 *, 0x31F7) = 0;
    M2C_FIELD(arg0, s8 *, 0x31F8) = 0;
    InitWorkerStorageSlots(arg0);
    ClearWorkerSlots(arg0);
    return arg0;
}

void Wireless_OnChannelEventState5F(void *arg0) {
    target_02020890(target_021a2b34, arg0);
}

