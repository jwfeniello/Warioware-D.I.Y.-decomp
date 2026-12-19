/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdWaitPrompt main_02049064_usa_m2c_stackargs_sweep_sp2p4_byte_s
#define ScriptCmdReadTrack main_02049868_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCGTSEditor target_020c27c8
#define gMusicEditTrack target_021a2c48
#define gTutorialScript target_021cc990
#define gScriptOperands target_021cc99c
#define __dynamic_cast target_020b6384
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoCGTSEditor;
extern s32 gMusicEditTrack;
extern s32 gTutorialScript;
extern u32 gScriptOperands;
s32 __dynamic_cast(s32 *, M2C_UNK *, M2C_UNK *, s32);
u8 ReadScriptU8(void **, u8 *, u32 *);
void * GetScriptVariableSlot(M2C_UNK *, u32);

s32 ScriptCmdWaitPrompt(void *arg0) {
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
        var_r0 = (s32 *) __dynamic_cast(var_r0, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, -1);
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

s32 ScriptCmdReadTrack(void *arg0) {
    u8 sp0;
    void *temp_r0;

    sp0 = 0;
    ReadScriptU8((void **) arg0, &sp0, &gScriptOperands);
    if ((u32) sp0 < 8U) {
        temp_r0 = GetScriptVariableSlot(&gTutorialScript, (u32) sp0);
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r0, s32 *, 0) = 0;
            M2C_FIELD(temp_r0, s32 *, 4) = (s32) gMusicEditTrack;
        }
    }
    return 1;
}

