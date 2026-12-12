/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StrToLongBase10 main_020ad0a4_usa_family
#define SetIrqDisableBit target_02094b80
#define HaltForever target_02094ec0
#define SetTouchCallbackLocked target_0209e740
#define ClearGlobalFlags5 target_020a2ee0
#define SendWirelessSetupCommands target_020a3554
#define StartWirelessAndCheck target_020a4d0c
#define SetGlobalField26 target_020a4fac
#define WirelessStartWithCallback target_0209f018
#define SendWirelessCommand29 target_020a0a2c
#define DisableIrq target_02094b6c
#define CallWithZeroFlag3 target_0209ef90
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


 SetIrqDisableBit();
 HaltForever();
 target_020acfdc_a1000();
 SetTouchCallbackLocked();
 ClearGlobalFlags5();
 SendWirelessSetupCommands();
 StartWirelessAndCheck();
 target_020a4d50();
 SetGlobalField26();
 target_020a5190();
extern M2C_UNK target_020c7ffc;
extern M2C_UNK target_021d7b80;
extern M2C_UNK target_021dd620;
s16 WirelessStartWithCallback();
s16 SendWirelessCommand29();
s32 DisableIrq();
s32 CallWithZeroFlag3();
void target_020a35e8();



void StrToLongBase10(void *arg0) {
    target_020acfdc_a1000(arg0, 0, 0xa);
}
