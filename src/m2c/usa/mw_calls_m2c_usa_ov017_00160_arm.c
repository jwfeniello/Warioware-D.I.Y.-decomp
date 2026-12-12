/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_021f17f0 ov017_021f17f0_usa_m2c
#define SaveSelectionAndExitScene ov017_021ef00c_usa_m2c
#define HideGraphicsEditorPanels ov017_021efaf0_usa_m2c
#define DrawSelectedObjectName_021f29d0 ov017_021f29d0_usa_m2c
#define ShowGraphicsModeControls_NoCursor ov017_021efb6c_usa_m2c
#define RefreshGraphicsSelectionView target_021ef75c
#define SetSceneDirtyFlag target_020022b0
#define DrawSpriteText_020376c4 target_020376c4
#define GetObjectNameString target_02031018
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


 SetSceneDirtyFlag();
 DrawSpriteText_020376c4();
 RefreshGraphicsSelectionView();
extern M2C_UNK target_021cad24;
extern s16 target_020c0b5c;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;
s32 GetObjectNameString();

void ClampInt_021f17f0(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void SaveSelectionAndExitScene(void *arg0) {
    target_020c0b5c = M2C_FIELD(arg0, s16 *, 0x2C62);
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void HideGraphicsEditorPanels(void *arg0) {
    RefreshGraphicsSelectionView();
    M2C_FIELD(arg0, u8 *, 0x597C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x597C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x6578) = (u8) (M2C_FIELD(arg0, u8 *, 0x6578) & ~1);
    M2C_FIELD(arg0, u8 *, 0x7AB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x7AB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0xAD84) = (u8) (M2C_FIELD(arg0, u8 *, 0xAD84) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9684) = (u8) (M2C_FIELD(arg0, u8 *, 0x9684) & ~1);
    M2C_FIELD(arg0, u8 *, 0xAAA4) = (u8) (M2C_FIELD(arg0, u8 *, 0xAAA4) & ~1);
    M2C_FIELD(arg0, u8 *, 0xAC14) = (u8) (M2C_FIELD(arg0, u8 *, 0xAC14) & ~1);
}

void DrawSelectedObjectName_021f29d0(s32 arg0) {
    DrawSpriteText_020376c4(arg0 + 0xBF70, GetObjectNameString(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c), 0xE);
}

void ShowGraphicsModeControls_NoCursor(void *arg0) {
    RefreshGraphicsSelectionView();
    M2C_FIELD(arg0, u8 *, 0x5D4C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x5D4C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x6578) = (u8) (M2C_FIELD(arg0, u8 *, 0x6578) & ~1);
    M2C_FIELD(arg0, u8 *, 0x7AB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x7AB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0xAD84) = (u8) (M2C_FIELD(arg0, u8 *, 0xAD84) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9684) = (u8) (M2C_FIELD(arg0, u8 *, 0x9684) & ~1);
    M2C_FIELD(arg0, u8 *, 0xAAA4) = (u8) (M2C_FIELD(arg0, u8 *, 0xAAA4) & ~1);
    M2C_FIELD(arg0, u8 *, 0xAC14) = (u8) (M2C_FIELD(arg0, u8 *, 0xAC14) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9F24) = (u8) ((M2C_FIELD(arg0, u8 *, 0x9F24) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xA094) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA094) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xA204) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA204) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xA374) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA374) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xA4E4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA4E4) & ~1) | 1);
}

