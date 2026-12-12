/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseTransferModeAndSave ov005_021e44b0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferIntroMessage ov005_021e506c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowTransferModePanel target_021e4690
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define SetTransferPromptEnabled target_02201bec
#define StartTransferPromptAnimation target_02202800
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern s32 target_021a2760;
extern s32 target_021a2d24;
s8 * GetMessageString();
void SetControlVisibility();
void CommitSaveWithWorkerSync();
void ShowTransferModePanel();
void SetTransferPromptCallback();
void SetTransferDialogText();
void SetTransferPromptEnabled();
void StartTransferPromptAnimation();

void CloseTransferModeAndSave(void *arg0) {
    SetControlVisibility(arg0 + 0x6E74, 1);
    SetControlVisibility(arg0 + 0x31EC, 0);
    M2C_FIELD(arg0, s32 *, 0x255C) = 0;
    ShowTransferModePanel(arg0, 1, 1, 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&target_021a2d24);
}

void ShowTransferIntroMessage(void *arg0) {
    SetTransferPromptEnabled(arg0, 0, 0);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, 0x7001D), 0);
}

