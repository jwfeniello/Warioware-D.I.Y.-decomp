/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScriptVariableSlot main_02048db8_usa_m2c_stackargs_sweep_sp2p4_byte
#define ScriptCmdSaveCanvas main_0204a61c_usa_m2c_stackargs_sweep_sp2p4_natural
#define ScriptCmdRestoreCanvas main_0204a65c_usa_m2c_stackargs_sweep_sp2p4_natural
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCGTGEditor target_020c27f8
#define __dynamic_cast target_020b6384
#define SaveFrameBuffersToBackup target_021f57ac
#define RestoreFrameBuffersFromBackup target_021f5800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoCGTGEditor;
s32 __dynamic_cast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void SaveFrameBuffersToBackup(void *);
void RestoreFrameBuffersFromBackup(void *);

void * GetScriptVariableSlot(s32 *arg0, u32 arg1) {
    if (arg1 < 8U) {
        return ((void *)arg0) + 0x4C + (arg1 * 8);
    }
    return NULL;
}

s32 ScriptCmdSaveCanvas(void *arg0) {
    s32 *var_r0;

    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) __dynamic_cast(var_r0, &gTypeInfoCDisplayObject, &gTypeInfoCGTGEditor, -1);
    }
    if (var_r0 == NULL) {
        return 1;
    }
    SaveFrameBuffersToBackup(var_r0);
    return 0;
}

s32 ScriptCmdRestoreCanvas(void *arg0) {
    s32 *var_r0;

    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) __dynamic_cast(var_r0, &gTypeInfoCDisplayObject, &gTypeInfoCGTGEditor, -1);
    }
    if (var_r0 == NULL) {
        return 1;
    }
    RestoreFrameBuffersFromBackup(var_r0);
    return 0;
}

