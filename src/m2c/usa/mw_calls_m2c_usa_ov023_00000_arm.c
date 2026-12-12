/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayClampedScore_021ea210 ov023_021ea210_usa_m2c
#define SetHelpMessageByMode_021ea350 ov023_021ea350_usa_m2c
#define ResetAnimation6 ov023_021ea37c_usa_m2c
#define SetAnimationFrame6 ov023_021ea398_usa_m2c
#define ClearSceneTilemaps_021ea2f8 ov023_021ea2f8_usa_m2c
#define StopSound_021ed554 ov023_021ed554_usa_m2c
#define SetAnimationFrame7 ov023_021ea2dc_usa_m2c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define CopyTilesWithDefault target_01ff87cc
#define FillTilemapRange target_02008e20
#define InitEditorControlAnimAndPosition target_021ee18c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define SetStageActorSpriteAnimation target_021ed604
#define GetSceneVariantSoundFlag target_021e42cc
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


 CopyTilesWithDefault();
 ApplySpriteIfEnabled();
 PlaySoundEffectAlt();
 FillTilemapRange();
 SetStageActorSpriteAnimation();
 ApplySceneLayerStep_021ed7c4();
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK InitEditorControlAnimAndPosition;
extern M2C_UNK target_021ee558;
s32 GetSceneVariantSoundFlag();

void DisplayClampedScore_021ea210(void *arg0) {
    s32 var_r1;

    var_r1 = M2C_FIELD(arg0, s32 *, 0x411F8);
    if (var_r1 > 0x3E7) {
        var_r1 = 0x3E7;
    }
    SetStageActorSpriteAnimation(arg0, var_r1);
}

void SetHelpMessageByMode_021ea350(s32 arg0) {
    s32 var_r1;

    if (GetSceneVariantSoundFlag() != 0) {
        var_r1 = 0x1E3;
    } else {
        var_r1 = 0x1E4;
    }
    ApplySpriteIfEnabled(arg0 + 0x411C8, var_r1);
}

void ResetAnimation6(void *arg0) {
    ApplySceneLayerStep_021ed7c4(arg0, 0, &InitEditorControlAnimAndPosition, 6);
}

void SetAnimationFrame6(void *arg0, s32 arg1) {
    ApplySceneLayerStep_021ed7c4(arg0, arg1 >> 0xC, &InitEditorControlAnimAndPosition, 6);
}

void ClearSceneTilemaps_021ea2f8(s32 arg0) {
    CopyTilesWithDefault(arg0 + 0x428CC, 0x16, 0);
    CopyTilesWithDefault(arg0 + 0x428CC, 0x26, 0);
    FillTilemapRange(&target_021a0af8, 0);
    FillTilemapRange(&target_021a0b48, 0);
}

void StopSound_021ed554(s32 arg0) {
    PlaySoundEffectAlt(arg0 + 0x46060, 0);
}

void SetAnimationFrame7(void *arg0, s32 arg1) {
    ApplySceneLayerStep_021ed7c4(arg0, arg1 >> 0xC, &target_021ee558, 7);
}

