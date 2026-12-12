/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorOverlayControl ov017_021f7654_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetAnimationActive target_0200ee2c
#define StartSlideInFromLeft target_0200f3b4_a1051944562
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
void SetAnimationActive(void *, s32);
void target_0200f3b4(void *, s32, u16, void *, s32);

void ShowEditorOverlayControl(void *arg0) {
    extern void StartSlideInFromLeft();
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    void *var_r3;

    var_r3 = arg0;
    outgoing_0 = M2C_FIELD(&target_020bfc00, s32 *, 0);
    if (arg0 != NULL) {
        var_r3 = arg0 + 0x38;
    }
    outgoing_4 = M2C_FIELD(&target_020bfc00, s32 *, 4);
    StartSlideInFromLeft(arg0 + 0x99A0, 0x48, 8U, var_r3, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    SetAnimationActive(arg0 + 0x99A0, 0);
    M2C_FIELD(arg0, s8 *, 0x24C5) = 1;
}

