/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneWithAnimationMode0 ov012_021e6fc8_usa_m2c
#define CloseSceneAndFlush ov012_021e6b58_usa_m2c
#define LoadEditorTextFieldTilemap ov012_021e7ae0_usa_m2c
#define DrawSelectedObjectName_021e7484 ov012_021e7484_usa_m2c
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define SetSpriteAnimation target_02002288
#define SetSceneDirtyFlag target_020022b0
#define FillTilemapRange target_02008e20
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define DrawSpriteText_020376c4 target_020376c4
#define GetMessageString target_0200c3cc
#define ClearObjectNameEntry target_02030f94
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


 LoadTwoResources();
 SetSpriteAnimation();
 SetSceneDirtyFlag();
 FillTilemapRange();
 LoadScreenTilemap();
 ClearAndInitRecord_0202e7c0();
 DrawSpriteText_020376c4();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ef1d0;
extern M2C_UNK target_021ef368;
extern M2C_UNK target_021ef378;
extern M2C_UNK target_021ef388;
extern s32 target_021a2c90;
extern s32 target_021a2c98;
extern s32 target_021a2ca0;
extern s32 target_021a2ca8;
extern s8 target_020c0b54;
s32 GetMessageString();
s32 ClearObjectNameEntry();

void ExitSceneWithAnimationMode0(void *arg0) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x1C);
    target_021a2c90 = 0;
    target_021a2ca0 = 0;
    target_020c0b54 = 1;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void CloseSceneAndFlush(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    ClearAndInitRecord_0202e7c0(&target_021a5d24);
}

void LoadEditorTextFieldTilemap(void *arg0) {
    s16 temp_r0;

    LoadTwoResources(&target_021ef1d0);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r0) {
    case 0:
        LoadScreenTilemap(&target_021a0ad0, &target_021ef368, 0, 0);
        break;
    case 2:
        LoadScreenTilemap(&target_021a0ad0, &target_021ef378, 0, 0);
        break;
    case 3:
        LoadScreenTilemap(&target_021a0ad0, &target_021ef388, 0, 0);
        break;
    }
    FillTilemapRange(&target_021a0b0c, 0);
}

void DrawSelectedObjectName_021e7484(s32 arg0) {
    s32 var_r1;

    if (target_021a2ca8 == 0) {
        return;
    }
    var_r1 = ClearObjectNameEntry(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c98);
    if (var_r1 == 0) {
        var_r1 = GetMessageString(&target_021a2760, 0x24);
    }
    DrawSpriteText_020376c4(arg0 + 0xCEEC, var_r1, 0xE);
}

