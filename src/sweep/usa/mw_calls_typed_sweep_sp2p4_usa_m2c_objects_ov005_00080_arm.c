/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeTransferState_021e525c ov005_021e525c_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferStateWithArg_021e53e0 ov005_021e53e0_usa_m2c_objects_sweep_sp2p4_args
#define CommitSaveAndStartTransferPrompt ov005_021e55ec_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnimationReset ov005_021e5c74_usa_m2c_objects_sweep_sp2p4_both
#define ChangeTransferStateAlt ov005_021e5d84_usa_m2c_objects_sweep_sp2p4_args
#define ResumeTransferPromptIfIdle ov005_021e6204_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define StartTransferPromptAnimation target_02202800
#define CommitSaveWithWorkerSync target_0202c25c
#define CloseTransferDialog target_021ff514
#define IsChannelIdle target_0201dc28
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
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
M2C_UNK CommitSaveWithWorkerSync();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK CloseTransferDialog();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_02205248;
extern M2C_UNK target_022055c8;
extern M2C_UNK target_02205ff0;
extern M2C_UNK target_02206038;
extern M2C_UNK target_02206078;
extern s32 target_021e5c74();
extern void *target_021a2b34;
s32 IsChannelIdle();
s32 MarkTransferPromptRequestAndCheckIdle();

void ChangeTransferState_021e525c(void *arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void ChangeTransferStateWithArg_021e53e0(void *arg0, M2C_UNK arg1) {
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void CommitSaveAndStartTransferPrompt(void *arg0) {
    CommitSaveWithWorkerSync(&target_021a2d24);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206078, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void StartTransferPromptAnimationReset(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206038, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ChangeTransferStateAlt(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022055c8, const Copy2 *, 0x0), 1);
}

void ResumeTransferPromptIfIdle(void *arg0, s32 arg1) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if (arg1 != 0) {
        CloseTransferDialog(arg0, 0);
        if (IsChannelIdle(target_021a2b34) == 0) {
            return;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x2551) == 0) {
        return;
    }
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205ff0, const Copy2 *, 0x0), 0);
    if (arg1 == 0) {
        return;
    }
    target_021e5c74(arg0);
}

