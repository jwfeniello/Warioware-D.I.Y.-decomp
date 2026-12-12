/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementCurrentEditorCounter ov017_021e93ec_usa_m2c_arity_frames_sweep_sp2p4_natural_o2p
#define IncrementCurrentEditorCounter ov017_021e944c_usa_m2c_arity_frames_sweep_sp2p4_natural_o2p
#define ApplyGraphicsListSelection target_021e94ac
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
extern s32 ApplyGraphicsListSelection();

void DecrementCurrentEditorCounter(void *arg0, s32 arg1) {
    s16 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r2) {
    case 6:
        M2C_FIELD(arg0, s32 *, 0x1DE10) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE10) - 1);
        break;
    case 7:
        M2C_FIELD(arg0, s32 *, 0x1DE28) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE28) - 1);
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x1DDF4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DDF4) - 1);
        break;
    }
    ApplyGraphicsListSelection(arg0, (void *) arg1);
}

void IncrementCurrentEditorCounter(void *arg0, s32 arg1) {
    s16 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r2) {
    case 6:
        M2C_FIELD(arg0, s32 *, 0x1DE10) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE10) + 1);
        break;
    case 7:
        M2C_FIELD(arg0, s32 *, 0x1DE28) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE28) + 1);
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x1DDF4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DDF4) + 1);
        break;
    }
    ApplyGraphicsListSelection(arg0, (void *) arg1);
}

