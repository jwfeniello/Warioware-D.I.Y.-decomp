/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCallSoundHandler main_0204bb98_usa_m2c_abi_sweep_sp2p4_natural
#define SetScriptSceneFlag main_0204bc70_usa_m2c_abi_sweep_sp2p4_natural
#define ScriptCmdSetEditorFlag main_0204bce4_usa_m2c_abi_sweep_sp2p4_natural
#define DynamicCast target_020b6384
#define ReadScriptBoolean target_0204c52c
#define SetEditorFlagAndResetCursor target_021e02f4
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
M2C_UNK SetEditorFlagAndResetCursor();
M2C_UNK RefreshInstrumentEditorTabs();
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c27b0;
extern M2C_UNK target_020c27c8;
extern M2C_UNK target_020c2840;
extern u32 target_021cc99c;
u8 ReadScriptBoolean();
void ** DynamicCast();

s32 ScriptCmdCallSoundHandler(void *arg0) {
    void **var_r0;

    var_r0 = M2C_FIELD(arg0, void ***, 8);
    if (var_r0 != NULL) {
        var_r0 = DynamicCast(var_r0, &target_020c0544, &target_020c27c8, -1);
    }
    if (var_r0 != NULL) {
        RefreshInstrumentEditorTabs();
    }
    return 0;
}

s32 SetScriptSceneFlag(void **arg0) {
    u8 sp0;
    s8 var_r1;
    void **var_r0;

    sp0 = 0;
    ReadScriptBoolean(arg0, &sp0, &target_021cc99c);
    var_r0 = M2C_FIELD(arg0, void ***, 8);
    if (var_r0 != NULL) {
        var_r0 = DynamicCast(var_r0, &target_020c0544, &target_020c2840, -1);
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

s32 ScriptCmdSetEditorFlag(void **arg0) {
    u8 sp0;
    M2C_UNK var_r1;
    void **var_r0;

    sp0 = 0;
    ReadScriptBoolean(arg0, &sp0, &target_021cc99c);
    var_r0 = M2C_FIELD(arg0, void ***, 8);
    if (var_r0 != NULL) {
        var_r0 = DynamicCast(var_r0, &target_020c0544, &target_020c27b0, -1);
    }
    if (var_r0 != NULL) {
        if (sp0 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetEditorFlagAndResetCursor(var_r0, var_r1);
    }
    return 1;
}

