/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsMainModeControls ov017_021ef5c4_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define RefreshGraphicsCanvasControls target_021ef030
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
extern s16 target_021a2b78;
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void SelectNodeEntry(void *, s16);
void RefreshGraphicsCanvasControls(void *);

void ShowGraphicsMainModeControls(void *arg0) {
    s32 var_r2;

    RefreshGraphicsCanvasControls(arg0);
    M2C_FIELD(arg0, u8 *, 0x90C4) = (u8) (M2C_FIELD(arg0, u8 *, 0x90C4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x93A4) = (u8) ((M2C_FIELD(arg0, u8 *, 0x93A4) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xAD84) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAD84) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0xAAA4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAAA4) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0xAC14) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAC14) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0xAEF4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAEF4) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xB064) = (u8) (M2C_FIELD(arg0, u8 *, 0xB064) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9D) == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0xB1D4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xB1D4) & ~1) | (var_r2 & 1));
    M2C_FIELD(arg0, u8 *, 0x3558) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3558) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0x30FC) = (u8) ((M2C_FIELD(arg0, u8 *, 0x30FC) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0x36CC) = (u8) ((M2C_FIELD(arg0, u8 *, 0x36CC) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    SetControlVisibility(arg0 + 0xBD28, 0);
    SelectNodeEntry(arg0 + 0x654C, target_021a2b78);
    SetControlVisibility(arg0 + 0x1C380, 1);
    SetEntryAnimation(arg0 + 0xE2C8, 0, (s32) M2C_FIELD(arg0, u8 *, 0x1CD9D));
    SetControlVisibility(arg0 + 0xE2C8, 1);
    SetControlVisibility(arg0 + 0xE158, 0);
    SetControlVisibility(arg0 + 0xEF20, 0);
}

