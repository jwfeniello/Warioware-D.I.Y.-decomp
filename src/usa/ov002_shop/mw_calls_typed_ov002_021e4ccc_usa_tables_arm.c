/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStagePlay ov002_021e4ccc_usa_tables
#define gPlayMode target_021a2c38
#define RequestSceneMode target_02002298
#define gSaveManager target_021a2d24
#define gEditLock target_021a2c24
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define GetThemeStageIndex target_021ec6dc
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define ResetPlaySettings target_021ec758
#define gSaveWorkBuffer target_021a5d24
#define gTutorialScript target_021cc990
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

s32 RequestSceneMode();
s32 CloseSceneFileAndWaitDevice();
s32 ResetPlaySettings();
extern s32 gSaveManager;
/* data_021a57bc: SaveRecord.stageScores (three u16 per stage). */
extern unsigned short target_021a57bc[SHOP_STAGES][3];
extern u8 gSaveStageThemes[SHOP_THEME_STAGES];
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. */
extern s32 gSaveWorkBuffer;
/* data_021cc990: the tutorial script control (IsTutorialScriptDone);
 * + 0xD0 is probably the running script's id. */
extern s32 gTutorialScript;
extern s32 gShopKind;
extern s32 gEditLock;
extern s32 gPlayMode;
extern unsigned short *gPlayHighScores;
extern s32 gPlayHighScoreCount;
extern u32 gPlaySet;
extern u32 gPlayRoundRule;
extern u32 gShopSlot;
s32 GetThemeStageIndex();

/* Done callback of the closing transition that starts a stage (steps 93
 * and 99): finishes the load into work buffer 0. In the record booth
 * (gShopKind 1) it requests the record room (ov007). Otherwise it plays stage
 * gShopSlot: the round rule is the stage itself, or for a Shuffle stage
 * with a theme the theme's rule (1 -> 0, 2 -> 2, 3 -> 3, 4 -> 4); rules
 * 0-4 play in scene mode 20 + rule, the others in mode 19. The play
 * settings are reset, then set for the stage: gPlayMode 2 (10 while the
 * tutorial script 0x42 runs), the stage's three scores, gPlaySet = stage
 * and gPlayRoundRule. gEditLock is set to 1. */
void StartStagePlay(ShopScene *scene) {
    s32 mode;
    s32 isThemeStage;
    u32 rule;
    u8 theme;

    CloseSceneFileAndWaitDevice(&gSaveManager, &gSaveWorkBuffer);
    /* kind != 1, written as two tests (a switch on the kind in the
     * original, probably). */
    if ((gShopKind == 0) || (gShopKind != 1)) {
        rule = gShopSlot;
        mode = SHOP_MODE_PLAY_STAGE;
        isThemeStage = GetThemeStageIndex(scene, rule) != -1;
        if (isThemeStage != 0) {
            theme = gSaveStageThemes[GetThemeStageIndex(scene, gShopSlot)];
            switch (theme) {
            default:
                break;
            case 1:
                rule = 0;
                break;
            case 2:
                rule = 2;
                break;
            case 3:
                rule = 3;
                break;
            case 4:
                rule = 4;
                break;
            }
        }
        switch (rule) {
        default:
            break;
        case 0:
            mode = SHOP_MODE_PLAY_STAGE_RULE;
            break;
        case 1:
            mode = SHOP_MODE_PLAY_STAGE_RULE + 1;
            break;
        case 2:
            mode = SHOP_MODE_PLAY_STAGE_RULE + 2;
            break;
        case 3:
            mode = SHOP_MODE_PLAY_STAGE_RULE + 3;
            break;
        case 4:
            mode = SHOP_MODE_PLAY_STAGE_RULE + 4;
            break;
        }
        RequestSceneMode(scene->base.manager, mode);
        ResetPlaySettings(scene);
        gPlayMode = 2;       /* PLAY_MODE_SETS (wwdiy/microgame_play.h) */
        gPlayHighScores = target_021a57bc[gShopSlot];
        gPlayHighScoreCount = 3;
        gPlaySet = gShopSlot;
        gPlayRoundRule = rule;
        if (*(s32 *)((u8 *)&gTutorialScript + 0xD0) == 0x42) {
            gPlayMode = 10;  /* PLAY_MODE_SETS_TO_BOSS */
        }
    } else {
        RequestSceneMode(scene->base.manager, SHOP_MODE_RECORD_PLAYER);
    }
    gEditLock = 1;
}
