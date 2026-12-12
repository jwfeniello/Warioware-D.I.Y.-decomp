/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorPromptBackground main_02038ca0_usa_m2c
#define ShowElementAtD4C main_02039834_usa_m2c
#define HideElementAtD4C main_0203984c_usa_m2c
#define InitSceneSubobjectD4C main_02039934_usa_m2c
#define ScrollBackgroundStep main_02038d8c_usa_m2c
#define UpdateSceneLayerScroll main_02038cf0_usa_m2c
#define SetAnimationActive target_0200ee2c
#define gScreens target_020c94f4
#define FillTilemapSequence target_02009770
#define SeekControlAnimationToEnd target_0200e360
#define UpdateVisibleTrack target_020172b0
#define ClampInt_02038110 target_02038110
#define DrawPromptText target_02038bbc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 FillTilemapSequence();
 SeekControlAnimationToEnd();
 SetAnimationActive();
 UpdateVisibleTrack();
 ClampInt_02038110();
 DrawPromptText();
extern M2C_UNK gScreens;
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
    M2C_FIELD(&gScreens, s32 *, 0x1E8) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x1E8) + var_ip);
    ClampInt_02038110(&target_020c96dc, -0x20, 0);
}

void UpdateSceneLayerScroll(s32 arg0) {
    UpdateVisibleTrack(arg0 + 0x22E4);
}

