/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCastObject main_02049064_usa_m2c_stackargs_sweep_sp2p4_byte_s
#define ScriptResetVariableSlot main_02049868_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define DynamicCast target_020b6384
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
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
extern s32 target_020c27c8;
extern s32 target_021a2c48;
extern s32 target_021cc990;
extern u32 target_021cc99c;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void * GetScriptVariableSlot(M2C_UNK *, u32);

s32 ScriptCmdCastObject(void *arg0) {
    s32 *temp_r0_2;
    s32 *var_r0;
    void *temp_r0;

    M2C_FIELD(arg0, s8 *, 0xD5) = 1;
    temp_r0 = M2C_FIELD(arg0, void **, 0x114);
    if ((temp_r0 != NULL) && (((u32) (M2C_FIELD(temp_r0, u8 *, 0x20) << 0x1C) >> 0x1F) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x21) = (u8) (M2C_FIELD(arg0, u8 *, 0x21) & ~1);
        return 0;
    }
    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c27c8, -1);
    }
    if (var_r0 != NULL) {
        temp_r0_2 = ((void *)var_r0) + 0x234B4;
        if ((temp_r0_2 != NULL) && (((u32) (M2C_FIELD(temp_r0_2, u8 *, 0x20) << 0x1C) >> 0x1F) != 0)) {
            M2C_FIELD(arg0, u8 *, 0x21) = (u8) (M2C_FIELD(arg0, u8 *, 0x21) & ~1);
            return 0;
        }
    }
    M2C_FIELD(arg0, s8 *, 0xD5) = 0;
    return 0;
}

s32 ScriptResetVariableSlot(void *arg0) {
    u8 sp0;
    void *temp_r0;

    sp0 = 0;
    ResolveScriptVariableOperandU8((void **) arg0, &sp0, &target_021cc99c);
    if ((u32) sp0 < 8U) {
        temp_r0 = GetScriptVariableSlot(&target_021cc990, (u32) sp0);
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r0, s32 *, 0) = 0;
            M2C_FIELD(temp_r0, s32 *, 4) = (s32) target_021a2c48;
        }
    }
    return 1;
}

