/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructNineVoltStage ov025_021e8080_usa_m2c_sweep_sp2p4_byte
#define NineVoltStage_UpdateWonOutro ov025_021ece7c_usa_m2c_sweep_sp2p4_byte
#define NineVoltStage_UpdateLostOutro ov025_021ecf90_usa_m2c_sweep_sp2p4_byte
#define ConstructTilemap target_02008c18
#define LoadTileResourceAt target_02008fac
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructTilemap target_02008c44
#define gMainBg1 target_021a0ae4
#define DestructSprite target_02012898
#define SetAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define PushNineVoltBlock target_021efc74
#define ConstructImageBuffer target_01ff81c4
#define ConstructTask target_0200138c
#define InitSoundHandle target_02005b54
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

/* Declared without arguments, with a result, as the generated source did: the
 * code depends on it. target_021de4e0 is the play scene's constructor (ov020). */
extern int ConstructImageBuffer(), ConstructTask(), InitSoundHandle(), ConstructTilemap(),
    DestructTilemap(), LoadTileResourceAt(), SetAnimationIfChanged(), SetControlVisibility(),
    ConstructSpriteB(), DestructSprite(), ConstructArrayElements(), target_021de4e0(),
    PushNineVoltBlock();

/* The constructor of 9-Volt's stage (CreateScene, SCENE_MODE_PLAY_NINE_VOLT):
 * the virtual base and the play scene first, then ov025's members.
 * NineVoltStage_SetUp loads their contents. */
NineVoltStage *ConstructNineVoltStage(NineVoltStage *stage) {
    ConstructTask(stage + 1);
    target_021de4e0(stage, gNineVoltConstructionTables);
    stage->play.vtable = gNineVoltStageVtable;
    *(void ***)(stage + 1) = gNineVoltStageVirtualBaseVtable;
    *(void ***)stage->play.control = gNineVoltStageControlVtable;
    ConstructImageBuffer(&stage->blankTile);
    ConstructArrayElements(stage->introMain, 5, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->introSub, 5, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->openMain, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->openSub, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->bossOpenMain, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->bossOpenSub, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->pit, NINE_VOLT_PIT_FRAMES, sizeof(BgLayer), ConstructTilemap, DestructTilemap);
    ConstructTilemap(&stage->streetMain);
    ConstructTilemap(&stage->streetSub);
    ConstructTilemap(&stage->skyMain);
    ConstructTilemap(&stage->skySub);
    ConstructTilemap(&stage->firstStreetMain);
    ConstructTilemap(&stage->firstStreetSub);
    ConstructTilemap(&stage->wonSkyMain);
    ConstructTilemap(&stage->wonSkySub);
    ConstructTilemap(&stage->lostSkyMain);
    ConstructTilemap(&stage->lostSkySub);
    ConstructTilemap(&stage->bossSkyMain);
    ConstructTilemap(&stage->bossSkySub);
    ConstructTilemap(&stage->scoreStreetMain);
    ConstructTilemap(&stage->scoreStreetSub);
    ConstructTilemap(&stage->castleSkyMain);
    ConstructTilemap(&stage->castleSkySub);
    ConstructTilemap(&stage->castleMain);
    ConstructTilemap(&stage->castleSub);
    ConstructArrayElements(stage->scoreDigits, NINE_VOLT_DIGITS, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&stage->livesLabel);
    ConstructSpriteB(&stage->nineVolt);
    ConstructSpriteB(&stage->block);
    ConstructSpriteB(&stage->coinMain);
    ConstructSpriteB(&stage->coinSub);
    ConstructSpriteB(&stage->board);
    ConstructSpriteB(&stage->eyes);
    ConstructSpriteB(&stage->powerUp);
    ConstructSpriteB(&stage->message);
    ConstructSpriteB(&stage->nameLabel);
    ConstructSpriteB(&stage->livesIcon);
    ConstructSpriteB(&stage->goSign);
    ConstructArrayElements(stage->topScoreDigits, NINE_VOLT_DIGITS, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    ConstructArrayElements(stage->castleSprites, NINE_VOLT_CASTLE_SPRITES, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    InitSoundHandle(stage->sound);
    stage->mainSprites.files[0] = 0;
    stage->mainSprites.files[1] = 0;
    stage->mainSprites.cells = 0;
    stage->mainSprites.animations = 0;
    stage->subSprites.files[0] = 0;
    stage->subSprites.files[1] = 0;
    stage->subSprites.cells = 0;
    stage->subSprites.animations = 0;
    stage->castle.files[0] = 0;
    stage->castle.files[1] = 0;
    stage->castle.cells = 0;
    stage->castle.animations = 0;
    stage->firstRound = 1;
    return stage;
}

/* updateWonOutro (slot 61): the block follows 9-Volt's head up as he hits
 * it; the sky is yellow from tick 6 to 90; the coins appear at tick 14; after
 * the third one (tick 81) the block is used up. */
void NineVoltStage_UpdateWonOutro(NineVoltStage *stage, int time) {
    int tick;

    tick = time >> 12;
    PushNineVoltBlock();
    if (tick >= 14) {
        SetControlVisibility(&stage->coinMain, 1);
        SetControlVisibility(&stage->coinSub, 1);
    }
    if ((tick >= 6) && (tick <= 90)) {
        LoadTileResourceAt(&gMainBg2, 0, &stage->wonSkyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->wonSkySub);
        stage->bossSky = 0U;
    } else if (stage->bossSky != 0) {
        LoadTileResourceAt(&gMainBg2, 0, &stage->bossSkyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->bossSkySub);
    } else {
        LoadTileResourceAt(&gMainBg2, 0, &stage->skyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->skySub);
    }
    if (tick < 81) {
        return;
    }
    SetAnimationIfChanged(stage->block.image, NINE_VOLT_ANIM_BLOCK_USED);
}

/* updateLostOutro (slot 62): the sky is purple from tick 6 to 90; a pit opens
 * in the street in three steps (ticks 17 to 19) and closes again (82 to 84);
 * at tick 76 the number of lives blinks one down. */
void NineVoltStage_UpdateLostOutro(NineVoltStage *stage, int time) {
    int tick;

    tick = time >> 12;
    PushNineVoltBlock();
    if ((tick >= 6) && (tick <= 90)) {
        LoadTileResourceAt(&gMainBg2, 0, &stage->lostSkyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->lostSkySub);
        stage->bossSky = 0U;
    } else if (stage->bossSky != 0) {
        LoadTileResourceAt(&gMainBg2, 0, &stage->bossSkyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->bossSkySub);
    } else {
        LoadTileResourceAt(&gMainBg2, 0, &stage->skyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->skySub);
    }
    if (tick <= 16) {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[0]);
    } else if (tick <= 17) {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[1]);
    } else if (tick <= 18) {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[2]);
    } else if (tick <= 81) {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[3]);
    } else if (tick <= 82) {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[4]);
    } else if (tick <= 83) {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[5]);
    } else {
        LoadTileResourceAt(&gMainBg1, 0, &stage->pit[0]);
    }
    if (tick < 76) {
        return;
    }
    SetAnimationIfChanged(stage->livesLabel.image, (short)(stage->play.lives + NINE_VOLT_SUB_LIFE_LOST));
}
