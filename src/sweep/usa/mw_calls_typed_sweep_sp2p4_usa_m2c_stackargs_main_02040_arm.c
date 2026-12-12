/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCallSoundHandler main_0204bb98_usa_m2c_stackargs_sweep_sp2p4_natural
#define SetScriptSceneFlag main_0204bc70_usa_m2c_stackargs_sweep_sp2p4_natural
#define SetScriptControlVisibility main_0204bd54_usa_m2c_stackargs_sweep_sp2p4_byte
#define DynamicCast target_020b6384
#define ReadScriptBoolean target_0204c52c
#define SetControlVisibility target_0200ea20
#define RefreshInstrumentEditorTabs target_021ebdfc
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
extern s32 target_020c27f8;
extern s32 target_020c2840;
extern u32 target_021cc99c;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
u8 ReadScriptBoolean(void **, u8 *, u32 *);
void SetControlVisibility(void *, s32);
void RefreshInstrumentEditorTabs(void *);

s32 ScriptCmdCallSoundHandler(void *arg0) {
    s32 *var_r0;

    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c27c8, -1);
    }
    if (var_r0 != NULL) {
        RefreshInstrumentEditorTabs(var_r0);
    }
    return 0;
}

s32 SetScriptSceneFlag(void **arg0) {
    u8 sp0;
    s32 *var_r0;
    s8 var_r1;

    sp0 = 0;
    ReadScriptBoolean(arg0, &sp0, &target_021cc99c);
    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c2840, -1);
    }
    if (var_r0 != NULL) {
        if (sp0 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        M2C_FIELD(var_r0, s8 *, 0x22455) = var_r1;
    }
    return 1;
}

s32 SetScriptControlVisibility(void **arg0) {
    u8 sp0;
    s32 *var_r0;
    s32 var_r1;

    sp0 = 0;
    ReadScriptBoolean(arg0, &sp0, &target_021cc99c);
    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c27f8, -1);
    }
    if (var_r0 != NULL) {
        if (sp0 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility(((void *)var_r0) + 0x9208, var_r1);
    }
    return 1;
}

