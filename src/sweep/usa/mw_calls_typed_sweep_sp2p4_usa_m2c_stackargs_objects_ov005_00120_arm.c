/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferMessageResult ov005_021e7140_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define ShowTransferMessageOrPrompt ov005_021e719c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferMessageOrSetCallback ov005_021e731c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferControlCallback_021e7710 ov005_021e7710_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowMenuTransferMessage target_021e7218
#define StartTransferTransitionWithSound target_021faf08
#define ConfigureTransferCallbacksAndReset target_021e7a48
#define StartPendingTransferPromptAction target_021fc0dc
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
extern M2C_UNK target_02205ee8;
extern M2C_UNK target_02205f30;
void ShowMenuTransferMessage();
void ConfigureTransferCallbacksAndReset();
void StartTransferTransitionWithSound();
void StartPendingTransferPromptAction();

void HandleTransferMessageResult(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    if (M2C_FIELD(arg0, u8 *, 0x25B4) != 0) {
        ConfigureTransferCallbacksAndReset(arg0);
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x25AD) != 0) {
        ShowMenuTransferMessage(arg0);
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205f30, const Copy2 *, 0x0));
}

void ShowTransferMessageOrPrompt(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x25AD) != 0) {
        ShowMenuTransferMessage(arg0);
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205f30, const Copy2 *, 0x0));
}

void ShowTransferMessageOrSetCallback(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x25AE) = 0;
    if (M2C_FIELD(arg0, u8 *, 0x25AD) != 0) {
        ShowMenuTransferMessage(arg0);
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205f30, const Copy2 *, 0x0));
}

void SetTransferControlCallback_021e7710(s32 arg0) {
    StartPendingTransferPromptAction((void *) arg0, M2C_FIELD(&target_02205ee8, const Copy2 *, 0x0));
}

