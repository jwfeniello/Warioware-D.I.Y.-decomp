/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSoundDataWhenIdle main_02005fb0_usa_m2c
#define WaitForDeviceWorkerThunk main_0200754c_usa_m2c
#define WorkerReadRequestHandler main_02006c44_usa_m2c
#define CallIfEnabled main_020075e0_usa_m2c
#define WorkerLoadRequestHandler main_02006c18_usa_m2c
#define IsLidOrWorkerIdle main_02007558_usa_m2c
#define WorkerWriteRequestHandler main_02006c70_usa_m2c
#define SetMasterVolume main_0200620c_usa_m2c
#define GetSlotValue3 target_02006248
#define CopyDefaultRect target_02003a88
#define ReadDeviceDataWithRetry target_02006d1c
#define WriteCartridgeBackupData target_02006f38
#define ReadCartridgeBackupData target_020071f8
#define WaitForDeviceWorker target_02007580
#define RetryCardOperation target_020076b4
#define CallSendSoundCommand17 target_0208bf6c
#define NNS_SndHeapClear target_0208dbbc
#define IsIdle target_0208dea0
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


 CopyDefaultRect();
 GetSlotValue3();
 ReadDeviceDataWithRetry();
 WriteCartridgeBackupData();
 ReadCartridgeBackupData();
 WaitForDeviceWorker();
 RetryCardOperation();
 CallSendSoundCommand17();
 NNS_SndHeapClear();
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a0920;
s32 IsIdle();

s32 LoadSoundDataWhenIdle(s32 arg0, s32 arg1, M2C_UNK arg2) {
    if (GetSlotValue3() == 0) {
        return 0;
    }
    RetryCardOperation(&target_0219f920);
    GetSlotValue3(arg0, arg1);
    NNS_SndHeapClear();
    if (IsIdle(arg2, GetSlotValue3(arg0, arg1)) != 0) {
        return 1;
    }
    return 0;
}

void WaitForDeviceWorkerThunk(void) {
    WaitForDeviceWorker();
}

void WorkerReadRequestHandler(void *arg0) {
    ReadDeviceDataWithRetry(&target_0219f920, M2C_FIELD(arg0, u32 *, 4), M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(&target_021a0920, s8 *, 0xD1) = 0;
}

void CallIfEnabled(void *arg0, M2C_UNK arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x10D0) == 0) {
        return;
    }
    CopyDefaultRect(arg1);
}

void WorkerLoadRequestHandler(void *arg0) {
    ReadCartridgeBackupData(&target_0219f920, M2C_FIELD(arg0, u32 *, 4), M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(&target_021a0920, s8 *, 0xD1) = 0;
}

s32 IsLidOrWorkerIdle(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x10D0) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, u8 *, 0x10D1) == 0) {
        return 1;
    }
    return 0;
}

void WorkerWriteRequestHandler(void *arg0) {
    WriteCartridgeBackupData(&target_0219f920, M2C_FIELD(arg0, u32 *, 4), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(&target_021a0920, s8 *, 0xD1) = 0;
}

void SetMasterVolume(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 > 0x7F) {
        return;
    }
    if (arg2 != 0) {
        M2C_FIELD(arg0, s32 *, 0xD50DC) = arg1;
    }
    CallSendSoundCommand17(arg1);
}

