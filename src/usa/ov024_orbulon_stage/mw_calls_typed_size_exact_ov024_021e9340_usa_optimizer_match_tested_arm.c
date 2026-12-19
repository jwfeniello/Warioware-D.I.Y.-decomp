/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_StartIntro ov024_021e9340_usa_optimizer_match
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define LoadPaletteFromBuffer target_02007b0c
#define LoadPaletteFile target_02007a58
#define SetTilemapFormatAndSize target_02008ddc
#define QueueObjCharFile target_0200b0d8
#define gBgLayers target_021a0ad0
#define SetRomDirectory target_0200136c
#define PlaySoundIfEnabled target_02005b84
#define FillTilemapRange target_02008e20
#define LoadMessageBank target_0200c2e0
#define gMessageBank target_021a2760
#define gOamSystem target_021a0b70
#define GetPaletteIndexForTarget target_02007eb0
#define SetSpriteAnimParams target_020118bc
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int GetPaletteIndexForTarget(int target);
unsigned int LoadPaletteFromBuffer(void *, const void *, int);
void SetRomDirectory(char *folder);
void PlaySoundIfEnabled(void *, int);
void LoadPaletteFile(PaletteBuffer *, char *file, int);
void LoadCharacterGraphicsFile(int target, char *file, int, int);
void SetTilemapFormatAndSize(BgLayer *, short size, int format);
void FillTilemapRange(BgLayer *, unsigned short cell);
void LoadScreenTilemap(BgLayer *, char *file, int, int);
void SetSpriteAnimationIndex(void *, short);
void QueueObjCharFile(OamSystem *, int engine, char *file, int, unsigned char);
void LoadMessageBank(MessageBank *, int bank);
void SetControlVisibility(void *, int);
void AddDisplayChild(void *, void *);
void SetSpriteAnimParams(void *, int, int, int);
extern MessageBank gMessageBank;

/* Starts the broadcast before the session (StartPlayIntro): the launch pad
 * with mountains behind it, the clouds on the top screen and, hidden until
 * the Diamond News logo has gone (OrbulonStage_IsIntroDone), the reporter
 * and everything that happens around the rocket. */
void OrbulonStage_StartIntro(OrbulonStage *stage) {
    int i;
    int j;
    SceneSprite *rocket;
    SceneSprite *orbulon;

    SetRomDirectory(gOrbulonFolder);
    STAGE_BOTTOM.layers = STAGE_LAYERS | SCREEN_LAYER_BG0;
    STAGE_TOP.layers = STAGE_LAYERS | SCREEN_LAYER_BG0;
    STAGE_BOTTOM.bg2.textSize = BG_SIZE_TALL;
    SetTilemapFormatAndSize(&gMainBg2, TILEMAP_SIZE_32x64, TILEMAP_TEXT);
    STAGE_TOP.bg2.textSize = BG_SIZE_TALL;
    SetTilemapFormatAndSize(&gSubBg2, TILEMAP_SIZE_32x64, TILEMAP_TEXT);
    STAGE_BOTTOM.bg01[1].charBase = 7;
    STAGE_TOP.bg01[1].charBase = 7;
    STAGE_BOTTOM.bg2.charBase = 6;
    STAGE_TOP.bg2.charBase = 6;
    STAGE_BOTTOM.priority[0] = 0;
    STAGE_BOTTOM.priority[1] = 1;
    STAGE_BOTTOM.priority[2] = 2;
    STAGE_TOP.priority[0] = 0;
    STAGE_TOP.priority[1] = 1;
    STAGE_TOP.priority[2] = 2;
    LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gOrbulonBgPalette, 0);
    LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gOrbulonBgPalette, 0);
    LoadPaletteFile(STAGE_PALETTE(TARGET_MAIN_OBJ), gOrbulonDemoPaletteFile, 0);
    LoadPaletteFile(STAGE_PALETTE(TARGET_SUB_OBJ), gOrbulonDemoPaletteFile, 0);
    LoadCharacterGraphicsFile(TARGET_MAIN_BG1, gOrbulonWallTilesFile, 0, 0);
    LoadCharacterGraphicsFile(TARGET_MAIN_BG2, gOrbulonMountainTilesFile, 0, 0);
    LoadCharacterGraphicsFile(TARGET_SUB_BG1, gOrbulonLogoTilesFile, 0, 0);
    LoadCharacterGraphicsFile(TARGET_SUB_BG2, gOrbulonSkyTilesFile, 0, 0);
    QueueObjCharFile(&gOamSystem, GRAPHICS_MAIN_ENGINE, gOrbulonDemoTilesFile, 0, 0U);
    QueueObjCharFile(&gOamSystem, GRAPHICS_SUB_ENGINE, gOrbulonDemoTilesFile, 0, 0U);
    LoadScreenTilemap(&gMainBg1, gOrbulonWallScreenFile, 0, 0);
    LoadScreenTilemap(&gMainBg2, gOrbulonMountainScreenFile, 0, 0);
    FillTilemapRange(&gSubBg1, 0U);
    LoadScreenTilemap(&gSubBg2, gOrbulonSkyScreenFile, 0, 0);
    gBgLayers[2].visible = 1;
    gBgLayers[6].visible = 1;
    gBgLayers[7].visible = 1;
    STAGE_USE_SPRITES(&stage->demoLive, stage->demoSprites);
    stage->demoLive.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->demoLive.image, ORBULON_DEMO_LIVE);
    stage->demoLive.x = 42;
    stage->demoLive.y = 22;
    SetControlVisibility(&stage->demoLive, 0);
    STAGE_USE_SPRITES(&stage->demoCloud, stage->demoSprites);
    stage->demoCloud.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->demoCloud.image, ORBULON_DEMO_CLOUD);
    stage->demoCloud.x = 154;
    stage->demoCloud.y = 65;
    STAGE_USE_SPRITES(&stage->reporter, stage->demoSprites);
    stage->reporter.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->reporter.image, ORBULON_DEMO_REPORTER);
    SetControlVisibility(&stage->reporter, 0);
    STAGE_USE_SPRITES(&stage->subtitleBand, stage->demoSprites);
    stage->subtitleBand.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->subtitleBand.image, ORBULON_DEMO_BAND);
    SetControlVisibility(&stage->subtitleBand, 0);
    for (i = 0; i < 2; i++) {
        rocket = &stage->demoRocket[i];
        STAGE_USE_SPRITES(rocket, stage->demoSprites);
        SetSpriteAnimationIndex(rocket->image, ORBULON_DEMO_ROCKET);
        stage->demoRocket[i].x = 75;
        stage->demoRocket[i].y = 80;
    }
    stage->demoRocket[0].target = SPRITE_BOTTOM_SCREEN;
    stage->demoRocket[1].target = SPRITE_TOP_SCREEN;
    SetControlVisibility(&stage->demoRocket[1], 0);
    STAGE_USE_SPRITES(&stage->oinker, stage->demoSprites);
    stage->oinker.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->oinker.image, ORBULON_DEMO_OINKER);
    SetControlVisibility(&stage->oinker, 0);
    STAGE_USE_SPRITES(&stage->demoSmoke, stage->demoSprites);
    stage->demoSmoke.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->demoSmoke.image, ORBULON_DEMO_NONE);
    SetControlVisibility(&stage->demoSmoke, 0);
    stage->demoSmoke.x = 75;
    stage->demoSmoke.y = 148;
    for (j = 0; j < 2; j++) {
        orbulon = &stage->demoOrbulon[j];
        STAGE_USE_SPRITES(orbulon, stage->demoSprites);
        SetSpriteAnimationIndex(orbulon->image, ORBULON_DEMO_ORBULON);
        SetControlVisibility(&stage->demoOrbulon[j], 0);
        stage->demoOrbulon[j].x = 75;
        stage->demoOrbulon[j].y = 148;
    }
    stage->demoOrbulon[0].target = SPRITE_BOTTOM_SCREEN;
    stage->demoOrbulon[1].target = SPRITE_TOP_SCREEN;
    STAGE_USE_SPRITES(&stage->liftoff, stage->demoSprites);
    stage->liftoff.target = SPRITE_BOTTOM_SCREEN;
    SetControlVisibility(&stage->liftoff, 0);
    STAGE_USE_SPRITES(&stage->demoPuff, stage->demoSprites);
    SetSpriteAnimationIndex(stage->demoPuff.image, ORBULON_DEMO_NONE);
    stage->demoPuff.target = SPRITE_BOTTOM_SCREEN;
    SetControlVisibility(&stage->demoPuff, 0);
    stage->demoPuff.x = 75;
    stage->demoPuff.y = 40;
    AddDisplayChild(&stage->play.stepList, &stage->demoLive);
    AddDisplayChild(&stage->play.stepList, &stage->demoCloud);
    AddDisplayChild(&stage->play.stepList, &stage->reporter);
    AddDisplayChild(&stage->play.stepList, &stage->subtitleBand);
    AddDisplayChild(&stage->play.stepList, &stage->liftoff);
    for (i = 0; i < 2; i++)
        AddDisplayChild(&stage->play.stepList, &stage->demoRocket[i]);
    AddDisplayChild(&stage->play.stepList, &stage->oinker);
    AddDisplayChild(&stage->play.stepList, &stage->demoSmoke);
    for (j = 0; j < 2; j++)
        AddDisplayChild(&stage->play.stepList, &stage->demoOrbulon[j]);
    AddDisplayChild(&stage->play.stepList, &stage->demoPuff);
    AddDisplayChild(&stage->play.stepList, &stage->subtitle);
    LoadMessageBank(&gMessageBank, ORBULON_MESSAGES);
    stage->subtitle.x = 128;
    stage->subtitle.y = 150;
    stage->skyScroll = 0;
    stage->introPhase = ORBULON_INTRO_LOGO;
    stage->subtitleStep = 0;
    stage->logoX = ORBULON_PIXELS(192);
    PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_INTRO);
    stage->lightningPlayed = 0;
    stage->faceSoundPlayed = 0;
    stage->faceSound2Played = 0;
}
