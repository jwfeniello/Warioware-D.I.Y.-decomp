/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallCheckNetworkRequestReady main_02025974_usa_m2c
#define Worker_CallFreeCallback main_020262b0_usa_m2c
#define Transfer_Call02020fe4_020263c8 main_020263c8_usa_m2c
#define Transfer_Call0202178c main_02026418_usa_m2c
#define Transfer_Call02021a78 main_0202647c_usa_m2c
#define IsTransferStateBReady main_020264d8_usa_m2c
#define IsTransferStateAReady main_020264ac_usa_m2c
#define Transfer_Call020219cc main_0202646c_usa_m2c
#define RequestWorkerUpdate target_02020fe4
#define ReleaseWorkerResources target_0202178c
#define InitPendingWorkerEntry target_020219cc
#define AdvanceToConnectedState target_02021a78
#define CheckNetworkRequestReady target_02025d0c
#define CallWorkerFreeCallback target_0202621c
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


 RequestWorkerUpdate();
 ReleaseWorkerResources();
 InitPendingWorkerEntry();
 AdvanceToConnectedState();
 CheckNetworkRequestReady();
 CallWorkerFreeCallback();
extern M2C_UNK *target_021a2b38;

void CallCheckNetworkRequestReady(void) {
    CheckNetworkRequestReady();
}

void Worker_CallFreeCallback(void) {
    CallWorkerFreeCallback(*target_021a2b38);
}

void Transfer_Call02020fe4_020263c8(s32 *arg0) {
    RequestWorkerUpdate(*arg0);
}

void Transfer_Call0202178c(M2C_UNK **arg0) {
    ReleaseWorkerResources(*arg0);
}

void Transfer_Call02021a78(s32 *arg0) {
    AdvanceToConnectedState(*arg0);
}

s32 IsTransferStateBReady(void **arg0) {
    void *temp_r0;

    temp_r0 = *arg0;
    if ((M2C_FIELD(temp_r0, u8 *, 0x31AC) != 0) && (M2C_FIELD(temp_r0, u8 *, 0x3116) == 0)) {
        return 1;
    }
    return 0;
}

s32 IsTransferStateAReady(void **arg0) {
    void *temp_r0;

    temp_r0 = *arg0;
    if ((M2C_FIELD(temp_r0, u8 *, 0x31AB) != 0) && (M2C_FIELD(temp_r0, u8 *, 0x3116) == 0)) {
        return 1;
    }
    return 0;
}

void Transfer_Call020219cc(s32 *arg0) {
    InitPendingWorkerEntry(*arg0);
}

