/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCallSoundHandler main_0204bb98_usa_m2c_abi_sweep_sp2p4_natural
#define SetScriptSceneFlag main_0204bc70_usa_m2c_abi_sweep_sp2p4_natural
#define ScriptCmdSetEditorFlag main_0204bce4_usa_m2c_abi_sweep_sp2p4_natural
#define DynamicCast target_020b6384
#define ReadScriptBoolean target_0204c52c
#define SetEditorFlagAndResetCursor target_021e02f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK SetEditorFlagAndResetCursor();
M2C_UNK target_021ebdfc();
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
        target_021ebdfc();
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

