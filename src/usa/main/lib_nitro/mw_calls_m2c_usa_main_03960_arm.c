/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockMutex_021d4a04 main_0209633c_usa_m2c
#define InitSoundSystemOnce main_020962f0_usa_m2c
#define SendSoundCommand17 main_020961f4_usa_m2c
#define LockMutex_021d4a04 main_02096328_usa_m2c
#define SendSoundCommand20_02096120 main_02096120_usa_m2c
#define SendSoundCommand12 main_02095fd4_usa_m2c
#define SendSoundCommand16 main_0209628c_usa_m2c
#define SendSoundCommand7 main_02096264_usa_m2c
#define SendSoundCommand25 main_02096214_usa_m2c
#define SendSoundCommand6 main_0209623c_usa_m2c
#define SendWirelessCommand12 main_020960a0_usa_m2c
#define PushCommand_impl target_020962ac
#define InitSoundSystemOnce_bss_021d4a00 target_021d4a00
#define ClearQuad_02093bcc target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define SND_CommandInit target_02096350
#define SND_AlarmInit target_02096a60
#define SNDi_SetAlarmHandler target_02096ab0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 ClearQuad_02093bcc();
 OS_LockMutex();
 OS_UnlockMutex();
 PushCommand_impl();
 SND_CommandInit();
 SND_AlarmInit();
extern M2C_UNK target_021d4a04;
extern s32 InitSoundSystemOnce_bss_021d4a00;
s32 SNDi_SetAlarmHandler();

void UnlockMutex_021d4a04(void) {
    OS_UnlockMutex(&target_021d4a04);
}

void InitSoundSystemOnce(void) {
    if (InitSoundSystemOnce_bss_021d4a00 != 0) {
        return;
    }
    InitSoundSystemOnce_bss_021d4a00 = 1;
    ClearQuad_02093bcc(&target_021d4a04);
    SND_CommandInit();
    SND_AlarmInit();
}

void SendSoundCommand17(s32 arg0) {
    PushCommand_impl(0x17, arg0, 0, 0U, 0);
}

void LockMutex_021d4a04(void) {
    OS_LockMutex(&target_021d4a04);
}

void SendSoundCommand20_02096120(s32 arg0, s32 arg1, u32 arg2) {
    PushCommand_impl(0x14, arg0, arg1, arg2, 0);
}

void SendSoundCommand12(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    PushCommand_impl(0xC, arg0, arg1, arg2, arg3);
}

void SendSoundCommand16(s32 arg0) {
    PushCommand_impl(0x16, arg0, 0, 0U, 0);
}

void SendSoundCommand7(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    PushCommand_impl(7, arg0 | (arg4 << 0x18), arg1, arg2, arg3);
}

void SendSoundCommand25(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    PushCommand_impl(0x19, arg0, arg1, arg2, arg3);
}

void SendSoundCommand6(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    PushCommand_impl(6, arg0, arg1, arg2, arg3);
}

void SendWirelessCommand12(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    PushCommand_impl(0x12, arg0, arg1, arg2, SNDi_SetAlarmHandler(arg0, arg3, arg4));
}

