/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetScriptSceneActionGlobals main_0204c464_usa_m2c
#define ScriptCmdSetBooleanFlag main_0204bff0_usa_m2c
#define ReadScriptBoolean target_0204c52c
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


 ReadScriptBoolean();
extern M2C_UNK target_020c975c;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2cac;
extern u32 target_021cc99c;

void ResetScriptSceneActionGlobals(void) {
    target_021a2c38 = 0;
    target_021a2c44 = 0;
    target_021a2c54 = 0;
    target_021a2c6c = 0;
    target_021a2c70 = 0;
    target_021a2c78 = 0;
    target_021a2c80 = 0;
    target_020c0b70 = 0x78;
    target_020c0b74 = 0;
    target_021a2cac = 0;
}

s32 ScriptCmdSetBooleanFlag(void **arg0) {
    u8 sp0;
    s8 var_r2;

    sp0 = 0;
    ReadScriptBoolean(arg0, &sp0, &target_021cc99c);
    if (sp0 == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(&target_020c975c, s8 *, 0x78) = var_r2;
    return 1;
}

