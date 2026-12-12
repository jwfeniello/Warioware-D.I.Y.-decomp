/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScriptVariableSlot main_02048db8_usa_m2c_stackargs_sweep_sp2p4_byte
#define ScriptCmdCallEditorHandler57ac main_0204a61c_usa_m2c_stackargs_sweep_sp2p4_natural
#define ScriptCmdCallEditorHandler5800 main_0204a65c_usa_m2c_stackargs_sweep_sp2p4_natural
#define DynamicCast target_020b6384
#define SaveFrameBuffersToBackup target_021f57ac
#define RestoreFrameBuffersFromBackup target_021f5800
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
extern s32 target_020c27f8;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void SaveFrameBuffersToBackup(void *);
void RestoreFrameBuffersFromBackup(void *);

void * GetScriptVariableSlot(s32 *arg0, u32 arg1) {
    if (arg1 < 8U) {
        return ((void *)arg0) + 0x4C + (arg1 * 8);
    }
    return NULL;
}

s32 ScriptCmdCallEditorHandler57ac(void *arg0) {
    s32 *var_r0;

    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c27f8, -1);
    }
    if (var_r0 == NULL) {
        return 1;
    }
    SaveFrameBuffersToBackup(var_r0);
    return 0;
}

s32 ScriptCmdCallEditorHandler5800(void *arg0) {
    s32 *var_r0;

    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c27f8, -1);
    }
    if (var_r0 == NULL) {
        return 1;
    }
    RestoreFrameBuffersFromBackup(var_r0);
    return 0;
}

