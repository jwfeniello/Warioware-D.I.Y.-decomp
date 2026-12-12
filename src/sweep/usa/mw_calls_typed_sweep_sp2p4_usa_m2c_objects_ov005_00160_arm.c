/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferControlCallback_021e840c ov005_021e840c_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferState_021e87f8 ov005_021e87f8_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferIdlePrompt ov005_021e88b8_usa_m2c_objects_sweep_sp2p4_args
#define ConfigureSceneCallbacks_021e67f0 target_021e67f0
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define SetTransferPromptCallback target_021fc004
#define DisableAllTransferSlots target_0220193c
#define StartTransferPromptAnimation target_02202800
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferIdleFlagSet target_022028b8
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK ConfigureSceneCallbacks_021e67f0();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK SetTransferPromptCallback();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205de8;
extern M2C_UNK target_02206020;
s32 MarkTransferPromptRequestAndCheckIdle();
s32 IsTransferIdleFlagSet();

void SetTransferControlCallback_021e840c(M2C_UNK arg0) {
    ConfigureSceneCallbacks_021e67f0(arg0, M2C_FIELD(&target_02205de8, const Copy2 *, 0x0));
}

void ChangeTransferState_021e87f8(M2C_UNK arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void StartTransferIdlePrompt(void *arg0) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if (IsTransferIdleFlagSet(arg0) == 0) {
        return;
    }
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206020, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

