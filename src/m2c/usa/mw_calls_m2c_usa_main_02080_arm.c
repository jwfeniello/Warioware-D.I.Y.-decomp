/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySpriteEntryParams main_0204f580_usa_m2c
#define PlayMenuSound main_0204d7e4_usa_m2c
#define FreeField10_0204ecfc main_0204ecfc_usa_m2c
#define CallShutdownSceneResources_0204e794 main_0204d7b4_usa_m2c
#define ClearGlobalBuffer main_0204d7cc_usa_m2c
#define CallInitScriptPointSceneA main_0204d768_usa_m2c
#define SetSpriteFrameFromBC_0204ed0c main_0204ed0c_usa_m2c
#define SetSpriteAnimationFromBC main_0204ed20_usa_m2c
#define SetSpriteParam0C main_0204f558_usa_m2c
#define HideTransferPromptControlsThunk_0204eafc main_0204eafc_usa_m2c
#define CallInitScriptPointSceneB main_0204d7c0_usa_m2c
#define SetSpriteParam08 main_0204f530_usa_m2c
#define SetEntryAnimation target_02011960
#define InitScriptPointScene target_0204d808
#define SetSpriteAnimation target_02002288
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CheckFileExistsWhenIdle target_0200604c
#define HideTransferPromptControls target_020387d4
#define ShutdownSceneResources_0204e794 target_0204e794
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


 SetSpriteAnimation();
 RequestSceneMode();
 SetSceneDirtyFlag();
 StartScreenFadeOnce();
 ResetMenuSoundState();
 CheckFileExistsWhenIdle();
 SetEntryAnimation();
 HideTransferPromptControls();
 InitScriptPointScene();
 ShutdownSceneResources_0204e794();
 target_0204f580();
extern M2C_UNK target_020ca010;

void ApplySpriteEntryParams(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r2;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_r0 != 0) {
        if (M2C_FIELD(arg0, u8 *, 4) != 0) {
            var_r2 = 1;
        } else {
            var_r2 = M2C_FIELD(arg0, s32 *, 0xC);
        }
        SetEntryAnimation(temp_r0, M2C_FIELD(arg0, s32 *, 8), var_r2);
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_r0_2 != 0) {
        SetEntryAnimation(temp_r0_2, M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC));
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_r0_3 == 0) {
        return;
    }
    SetEntryAnimation(temp_r0_3, 0, 0);
}

void PlayMenuSound(void) {
    CheckFileExistsWhenIdle(&target_020ca010, 0xF);
    StartScreenFadeOnce(&target_020ca010, 0x154);
}

void FreeField10_0204ecfc(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void CallShutdownSceneResources_0204e794(void) {
    ShutdownSceneResources_0204e794();
}

void ClearGlobalBuffer(void) {
    ResetMenuSoundState(&target_020ca010, 0x10);
}

void CallInitScriptPointSceneA(void) {
    InitScriptPointScene();
}

void SetSpriteFrameFromBC_0204ed0c(void *arg0, void *arg1) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg1, u8 *, 0xBC));
}

void SetSpriteAnimationFromBC(void *arg0, void *arg1) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg1, u8 *, 0xBC));
}

s32 SetSpriteParam0C(void *arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 2)) {
        M2C_FIELD(arg0, s32 *, 0xC) = arg1;
        target_0204f580();
    }
    return M2C_FIELD(arg0, s32 *, 0xC);
}

void HideTransferPromptControlsThunk_0204eafc(void) {
    HideTransferPromptControls();
}

void CallInitScriptPointSceneB(void) {
    InitScriptPointScene();
}

s32 SetSpriteParam08(void *arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 3)) {
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        target_0204f580();
    }
    return M2C_FIELD(arg0, s32 *, 8);
}

