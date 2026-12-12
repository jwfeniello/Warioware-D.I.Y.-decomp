/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameObjectNameTaken main_0203187c_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define IsObjectAnimationNameTaken main_020318e8_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define strcmp target_020ab570
#define IsObjectSlotUsed target_02030964
#define HasObjectAnimationFrames target_0203099c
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
s32 IsObjectSlotUsed();
s32 HasObjectAnimationFrames();
s32 strcmp();

s32 IsMicrogameObjectNameTaken(s32 arg0, M2C_UNK arg1, s32 arg2) {
    s32 var_r6;

    var_r6 = 0;
    while (var_r6 < 0xF) {
        if ((var_r6 != arg2) && (IsObjectSlotUsed(arg0, var_r6) != 0) && (strcmp((var_r6 * 0x88) + (arg0 + 0xB106), arg1) == 0)) {
            return 1;
        }
        var_r6 += 1;
    }
    return 0;
}

s32 IsObjectAnimationNameTaken(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    s32 var_r7;

    var_r7 = 0;
    while (var_r7 < 4) {
        if ((var_r7 != arg3) && (HasObjectAnimationFrames(arg0, arg2, var_r7) != 0) && (strcmp((var_r7 * 0x1C) + ((arg2 * 0x88) + (arg0 + 0xB11F)), arg1) == 0)) {
            return 1;
        }
        var_r7 += 1;
    }
    return 0;
}

