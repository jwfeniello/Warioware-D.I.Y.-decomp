/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptWithCallback ov005_021e3e84_usa_m2c_objects_sweep_sp2p4_both
#define ResetMenuSoundState target_02005f8c
#define SetTransferPromptCallback target_021fc004
#define UpdateTransferChoiceWidgets target_02201a5c
#define ConfigureTransferTransition target_0220276c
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
M2C_UNK ResetMenuSoundState();
M2C_UNK target_0204020c();
M2C_UNK SetTransferPromptCallback();
M2C_UNK UpdateTransferChoiceWidgets();
M2C_UNK ConfigureTransferTransition();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_022061b8;

void ShowTransferPromptWithCallback(void *arg0, s32 arg1) {
    target_0204020c(arg0 + 0x191F4);
    if (arg1 != 0) {
        UpdateTransferChoiceWidgets(arg0, arg1, 1, 1);
    }
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_022061b8, const Copy2 *, 0x0), 0, 1, 1);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    ResetMenuSoundState(&target_020ca010, 0x10);
}

