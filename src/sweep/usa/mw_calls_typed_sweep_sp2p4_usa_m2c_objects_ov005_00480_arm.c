/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferPromptWithSound ov005_021f5ec0_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnim5db8 ov005_021f5fd4_usa_m2c_objects_sweep_sp2p4_args
#define PlayTransferPromptSequenceB ov005_021f6008_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferTransitionWithSoundB ov005_021f6660_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define SetTransferPromptCallback target_021fc004
#define PlaySoundEffectAlt target_02005bb0
#define ResetMenuSoundState target_02005f8c
#define HideTransferPromptControls target_020387d4
#define DisableAllTransferSlots target_0220193c
#define ConfigureTransferTransition target_0220276c
#define CheckTransferPromptState target_021fc1f4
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
M2C_UNK PlaySoundEffectAlt();
M2C_UNK ResetMenuSoundState();
M2C_UNK HideTransferPromptControls();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferPromptCallback();
M2C_UNK DisableAllTransferSlots();
M2C_UNK ConfigureTransferTransition();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_02205760;
extern M2C_UNK target_02205db8;
extern M2C_UNK target_02205df0;
extern M2C_UNK target_02206298;
s32 CheckTransferPromptState();

void FinishTransferPromptWithSound(void *arg0) {
    if (CheckTransferPromptState() != 0) {
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
        return;
    }
    HideTransferPromptControls(arg0);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    PlaySoundEffectAlt(arg0 + 0x4BB80, 0xF);
}

void StartTransferPromptAnim5db8(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205db8, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void PlayTransferPromptSequenceB(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205df0, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205760, const Copy2 *, 0x0), 0);
}

void ShowTransferTransitionWithSoundB(void *arg0) {
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02206298, const Copy2 *, 0x0), 0, 1, 1);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    ResetMenuSoundState(&target_020ca010, 0x10);
}

