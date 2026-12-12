/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTrackPlayMarker ov018_021f706c_usa_refined
#define SetControlVisibility target_0200ea20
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


M2C_UNK SetControlVisibility();
extern s32 target_021a2c0c;
extern u8 target_021a2b75;

void UpdateTrackPlayMarker(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_ip;
    s32 temp_lr;

    if ((M2C_FIELD(arg0, u8 *, 0x1C5D0) != 0) && (M2C_FIELD(arg0, u8 *, 0x1C5D2) != 0) && (arg1 != M2C_FIELD(arg0, s32 *, 0x209EC))) {
        SetControlVisibility((void *) (((arg1 + 0xB) * 0x170) + (s32) (arg0 + 0xCE94)), 0);
        return;
    }
    if ((target_021a2b75 != 0) && (arg1 != target_021a2c0c)) {
        SetControlVisibility((void *) (((arg1 + 0xB) * 0x170) + (s32) (arg0 + 0xCE94)), 0);
        return;
    }
    if (arg2 > 0) {
        temp_lr = M2C_FIELD(arg0, s32 *, 0x1C5CC);
        if (temp_lr != 2) {
            var_ip = 0;
            if (temp_lr == 1) {
                var_ip = 1;
            }
            if (temp_lr == 5) {
                var_ip = 1;
            }
            if (arg3 != 0) {
                var_ip = 1;
            }
            if (M2C_FIELD(arg0, u8 *, 0x1C5D3) != 0) {
                var_ip = 1;
            }
            if (var_ip != 0) {
                M2C_FIELD((((arg1 + 0xB) * 0x170) + (s32) arg0), s16 *, 0xCEA8) = (s16) arg2;
                return;
            }
            SetControlVisibility((void *) (((arg1 + 0xB) * 0x170) + (s32) (arg0 + 0xCE94)), 0);
            return;
        }
    }
    SetControlVisibility((void *) (((arg1 + 0xB) * 0x170) + (s32) (arg0 + 0xCE94)), 0);
}

