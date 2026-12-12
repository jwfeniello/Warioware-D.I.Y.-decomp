/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitCardCommand main_0209b210_usa_family
#define WaitWhileBusy_0209b550 target_0209b550_a1002
#define MicGetResultCallback target_0209b540_a1001
#define SVC_WaitByLoop target_02094bdc
#define HaltForever target_02094ec0
#define TailCall_02097064 target_02097058
#define SendPxiCommand5 target_0209cd48
#define GetGlobal021d6740 target_0209d3a4
#define FsSyncCall_ba88 target_0209bb10
#define PM_SetLCDPower target_0209c234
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


 SVC_WaitByLoop();
 HaltForever();
 TailCall_02097064();
 target_02097164();
 WaitWhileBusy_0209b550();
 SendPxiCommand5();
extern M2C_UNK target_021d66ac_a1003;
extern s32 target_0209b0e4_a1000();
extern s32 target_0209c5c0();
extern s32 target_0209c66c();
extern s32 GetGlobal021d6740();
s32 target_020971b0();
s32 target_020971d4();
s32 FsSyncCall_ba88();
s32 PM_SetLCDPower();
s32 target_0209c254();
void target_0209c720();
void MicGetResultCallback();



s32 WaitCardCommand(s32 arg0) {
    s32 temp_r0;

    temp_r0 = target_0209b0e4_a1000(arg0, MicGetResultCallback, 0);
    M2C_FIELD(&target_021d66ac_a1003, s32 *, 0x10) = temp_r0;
    if (temp_r0 == 0) {
        WaitWhileBusy_0209b550();
    }
    return M2C_FIELD(&target_021d66ac_a1003, s32 *, 0x10);
}
