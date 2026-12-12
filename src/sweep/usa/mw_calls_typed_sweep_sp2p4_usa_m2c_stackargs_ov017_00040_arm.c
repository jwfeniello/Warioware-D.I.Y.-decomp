/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFieldAndResetCastSprite_021ea254 ov017_021ea254_usa_m2c_stackargs_sweep_sp2p4_natural
#define ClearFieldAndResetCastSprite_021ea334 ov017_021ea334_usa_m2c_stackargs_sweep_sp2p4_natural
#define ClearFieldAndResetCastSprite_021ea418 ov017_021ea418_usa_m2c_stackargs_sweep_sp2p4_natural
#define ClearFieldAndResetCastSprite_021ea4f8 ov017_021ea4f8_usa_m2c_stackargs_sweep_sp2p4_natural
#define DynamicCast target_020b6384
#define SetEntryAnimation target_02011960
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
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void SetEntryAnimation(void *, s32, s32);

void ClearFieldAndResetCastSprite_021ea254(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    M2C_FIELD(arg0, s32 *, 0x1DD78) = 0;
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 == NULL) {
        return;
    }
    SetEntryAnimation(var_r1, 0, 0);
}

void ClearFieldAndResetCastSprite_021ea334(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    M2C_FIELD(arg0, s32 *, 0x1DD78) = 0;
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 == NULL) {
        return;
    }
    SetEntryAnimation(var_r1, 0, 0);
}

void ClearFieldAndResetCastSprite_021ea418(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    M2C_FIELD(arg0, s32 *, 0x1DD74) = 0;
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 == NULL) {
        return;
    }
    SetEntryAnimation(var_r1, 0, 0);
}

void ClearFieldAndResetCastSprite_021ea4f8(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    M2C_FIELD(arg0, s32 *, 0x1DD74) = 0;
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 == NULL) {
        return;
    }
    SetEntryAnimation(var_r1, 0, 0);
}

