/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorPromptBackground main_02038ca0_usa_m2c
#define ShowElementAtD4C main_02039834_usa_m2c
#define HideElementAtD4C main_0203984c_usa_m2c
#define InitSceneSubobjectD4C main_02039934_usa_m2c
#define ScrollBackgroundStep main_02038d8c_usa_m2c
#define UpdateSceneLayerScroll main_02038cf0_usa_m2c
#define SetAnimationActive target_0200ee2c
#define FillTilemapSequence target_02009770
#define SeekControlAnimationToEnd target_0200e360
#define UpdateVisibleTrack target_020172b0
#define ClampInt_02038110 target_02038110
#define DrawPromptText target_02038bbc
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


 FillTilemapSequence();
 SeekControlAnimationToEnd();
 SetAnimationActive();
 UpdateVisibleTrack();
 ClampInt_02038110();
 DrawPromptText();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c96dc;
extern M2C_UNK target_021a0af8;

void DrawEditorPromptBackground(void *arg0) {
    DrawPromptText();
    FillTilemapSequence(&target_021a0af8, 0, 0, 0x330, 0x20, 3);
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
}

void ShowElementAtD4C(s32 arg0) {
    SetAnimationActive(arg0 + 0xD4C, 1);
}

void HideElementAtD4C(s32 arg0) {
    SetAnimationActive(arg0 + 0xD4C, 0);
}

void InitSceneSubobjectD4C(s32 arg0) {
    SeekControlAnimationToEnd(arg0 + 0xD4C);
}

void ScrollBackgroundStep(void *arg0) {
    s32 var_ip;

    if (M2C_FIELD(arg0, u8 *, 0x24C5) != 0) {
        var_ip = -2;
    } else {
        var_ip = 2;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) + var_ip);
    ClampInt_02038110(&target_020c96dc, -0x20, 0);
}

void UpdateSceneLayerScroll(s32 arg0) {
    UpdateVisibleTrack(arg0 + 0x22E4);
}

