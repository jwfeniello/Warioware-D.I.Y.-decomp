/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsArrangementModeAtMost2 ov018_021f79a0_usa_m2c
#define ExitMusicEditorToSceneMode4_Style3 ov018_021f7828_usa_m2c
#define GetCurrentSoundSelectionValue ov018_021f78e4_usa_m2c
#define ExitMusicEditorToSceneMode4_Style5_Flag1 ov018_021f773c_usa_m2c
#define IsArrangementMode5 ov018_021f7928_usa_m2c
#define GetCurrentSoundSelectionByte ov018_021f78a0_usa_m2c
#define IsSoundOptionFlag3Clear ov018_021f7a04_usa_m2c
#define ExitMusicEditorToSceneMode4_Style5 ov018_021f77b0_usa_m2c
#define IsSoundOptionFlag5Clear ov018_021f7a48_usa_m2c
#define PrepareSongEditorExit ov018_021f7690_usa_m2c
#define IsArrangementMode1 ov018_021f7940_usa_m2c
#define IsSoundOptionFlag4Clear ov018_021f79c0_usa_m2c
#define RequestSceneMode target_02002298
#define SetSpriteAnimation target_02002288
#define ClearSlotFlag target_02031f8c
#define SaveSongUndoSnapshot target_021f4584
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
 ClearSlotFlag();
 SaveSongUndoSnapshot();
extern M2C_UNK target_021cad24;
extern s32 target_020c0b60;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2be8;
extern s32 target_021a2c20;
extern s32 target_021a2c24;
extern s32 target_021a2c40;
extern s32 target_021a2c4c;
extern s32 target_021a2c60;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
extern u32 target_021a2bac;
extern u32 target_021a2bfc;
extern u8 *target_021a2c1c;
extern u8 *target_021a2c50;
extern u8 target_021a2b60;
extern u8 target_021a2b6a;
extern u8 target_021a2b75;
s32 target_021f7928();

s32 IsArrangementModeAtMost2(void) {
    if ((u32) M2C_FIELD(target_021a2c1c, u8 *, 6) <= 2U) {
        return 1;
    }
    return 0;
}

void ExitMusicEditorToSceneMode4_Style3(void *arg0) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 0;
    target_021a2b98 = 3;
    target_021a2c60 = 2;
    target_020c0b55 = 0;
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

s32 GetCurrentSoundSelectionValue(void) {
    if ((target_021f7928() != 0) && (target_021a2b75 == 0)) {
        return (s32) target_021a2b60;
    }
    return (s32) *target_021a2c1c;
}

void ExitMusicEditorToSceneMode4_Style5_Flag1(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 1;
    target_021a2b98 = 5;
    target_021a2c60 = 2;
    target_020c0b55 = 1;
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

s32 IsArrangementMode5(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 5) {
        return 1;
    }
    return 0;
}

u8 GetCurrentSoundSelectionByte(void) {
    if ((target_021f7928() != 0) && (target_021a2b75 == 0)) {
        return target_021a2b6a;
    }
    return M2C_FIELD(target_021a2c1c, u8 *, 1);
}

s32 IsSoundOptionFlag3Clear(void) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(target_021a2c1c, u8 *, 3) == 0) {
        return 1;
    }
    return 0;
}

void ExitMusicEditorToSceneMode4_Style5(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 1;
    target_021a2b98 = 5;
    target_021a2c60 = 2;
    target_020c0b55 = 0;
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

s32 IsSoundOptionFlag5Clear(void) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(target_021a2c1c, u8 *, 5) == 0) {
        return 1;
    }
    return 0;
}

void PrepareSongEditorExit(void *arg0) {
    SaveSongUndoSnapshot();
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0xC);
    ClearSlotFlag(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bfc);
    target_021a2be8 = target_021a2c20;
    target_021a2c50 = target_021a2c1c;
    target_021a2c4c = 0;
    target_021a2c40 = (s32) M2C_FIELD(target_021a2c1c, u8 *, 0);
    target_020c0b60 = (s32) M2C_FIELD(target_021a2c1c, u8 *, 1);
    target_021a2bac = target_021a2bfc;
}

s32 IsArrangementMode1(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 1) {
        return 1;
    }
    return 0;
}

s32 IsSoundOptionFlag4Clear(void) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(target_021a2c1c, u8 *, 4) == 0) {
        return 1;
    }
    return 0;
}

