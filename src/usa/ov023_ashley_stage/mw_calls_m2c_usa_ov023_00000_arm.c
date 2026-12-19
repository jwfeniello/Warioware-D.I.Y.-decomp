/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_ShowScore ov023_021ea210_usa_m2c
#define AshleyStage_OnTimeUp ov023_021ea350_usa_m2c
#define AshleyStage_OnResult ov023_021ea37c_usa_m2c
#define AshleyStage_UpdateResult ov023_021ea398_usa_m2c
#define AshleyStage_OnPlay ov023_021ea2f8_usa_m2c
#define AshleyStage_OnPause ov023_021ed554_usa_m2c
#define AshleyStage_UpdateCommand ov023_021ea2dc_usa_m2c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define SetStageActorSpriteAnimation target_021ed604
#define GetSceneVariantSoundFlag target_021e42cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 QueueCanvasToVram();
 PlaySoundIfEnabled();
 PlaySoundEffectAlt();
 FillTilemapRange();
 SetStageActorSpriteAnimation();
 ApplySceneLayerStep_021ed7c4();
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021ee18c;
extern M2C_UNK target_021ee558;
s32 GetSceneVariantSoundFlag();

void AshleyStage_ShowScore(void *arg0) {
    s32 var_r1;

    var_r1 = M2C_FIELD(arg0, s32 *, 0x411F8);
    if (var_r1 > 0x3E7) {
        var_r1 = 0x3E7;
    }
    SetStageActorSpriteAnimation(arg0, var_r1);
}

void AshleyStage_OnTimeUp(s32 arg0) {
    s32 var_r1;

    if (GetSceneVariantSoundFlag() != 0) {
        var_r1 = 0x1E3;
    } else {
        var_r1 = 0x1E4;
    }
    PlaySoundIfEnabled(arg0 + 0x411C8, var_r1);
}

void AshleyStage_OnResult(void *arg0) {
    ApplySceneLayerStep_021ed7c4(arg0, 0, &target_021ee18c, 6);
}

void AshleyStage_UpdateResult(void *arg0, s32 arg1) {
    ApplySceneLayerStep_021ed7c4(arg0, arg1 >> 0xC, &target_021ee18c, 6);
}

void AshleyStage_OnPlay(s32 arg0) {
    QueueCanvasToVram(arg0 + 0x428CC, 0x16, 0);
    QueueCanvasToVram(arg0 + 0x428CC, 0x26, 0);
    FillTilemapRange(&target_021a0af8, 0);
    FillTilemapRange(&target_021a0b48, 0);
}

void AshleyStage_OnPause(s32 arg0) {
    PlaySoundEffectAlt(arg0 + 0x46060, 0);
}

void AshleyStage_UpdateCommand(void *arg0, s32 arg1) {
    ApplySceneLayerStep_021ed7c4(arg0, arg1 >> 0xC, &target_021ee558, 7);
}

