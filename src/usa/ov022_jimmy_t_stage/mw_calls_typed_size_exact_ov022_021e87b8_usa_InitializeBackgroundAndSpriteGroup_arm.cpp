/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_StartIntro ov022_021e87b8_usa_InitializeBackgroundAndSpriteGroup
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define QueueObjCharData target_0200b1c0
#define LoadPaletteFile target_02007a58
#define LoadPaletteFromBuffer target_02007b0c
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define SetRomDirectory target_0200136c
#define PlaySoundIfEnabled target_02005b84
#define gOamSystem target_021a0b70
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern char gJimmyTDirectory[], gJimmyTIntroPaletteFile[];
extern u8 gJimmyTSpritePalette[], gJimmyTBottomSpriteChars[], gJimmyTTopSpriteChars[];
int GetPaletteIndexForTarget(int);
int SetRomDirectory(char *), QueueObjCharData(OamSystem *, int, u8 *, int, int),
    LoadPaletteFile(PaletteBuffer *, char *, int), LoadPaletteFromBuffer(PaletteBuffer *, u8 *, int),
    QueueCanvasToVram(CanvasSurface *, int, int), LoadTileResourceAt(BgLayer *, int, Tilemap *),
    SetSpriteAnimParams(StageSprite *, int, int, int), SetSpriteAnimationIndex(SpriteImage *, int),
    SetControlVisibility(StageSprite *, int), AddDisplayChild(PlayList *, StageSprite *),
    PlaySoundIfEnabled(u8 *, int);
}

/* Hook startIntro: the first picture of the opening film, Jimmy's face in
 * grey on the top screen and his fist on the bottom one, with the hand,
 * the words and the four life notes still hidden. */
extern "C" void JimmyTStage_StartIntro(JimmyTStage *stage) {
  int i;
  int j;

  SetRomDirectory(gJimmyTDirectory);
  gStageDisplay.main.layers = SCREEN_LAYER_BG0 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
  gStageDisplay.sub.layers = SCREEN_LAYER_BG0 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
  gStageDisplay.main.bg01[1].charBase = 2;
  gStageDisplay.sub.bg01[1].charBase = 2;
  gStageDisplay.main.bg2.charBase = 4;
  gStageDisplay.sub.bg2.charBase = 4;
  gStageDisplay.main.priority[0] = 0;
  gStageDisplay.main.priority[1] = 1;
  gStageDisplay.main.priority[2] = 2;
  gStageDisplay.sub.priority[0] = 0;
  gStageDisplay.sub.priority[1] = 1;
  gStageDisplay.sub.priority[2] = 2;
  QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gJimmyTBottomSpriteChars, 0, 1U);
  QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gJimmyTTopSpriteChars, 0, 1U);
  LoadPaletteFile(STAGE_PALETTE(STAGE_BOTTOM_BG), gJimmyTIntroPaletteFile, 0);
  LoadPaletteFile(STAGE_PALETTE(STAGE_TOP_BG), gJimmyTIntroPaletteFile, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gJimmyTSpritePalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_OBJ), gJimmyTSpritePalette, 0);
  QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_FIST], STAGE_BOTTOM_BG | 2, 0);
  LoadTileResourceAt(&gMainBg2, 0, &stage->introTilemaps[JIMMY_INTRO_FIST]);
  QueueCanvasToVram(&stage->introImages[JIMMY_INTRO_FACE], STAGE_TOP_BG | 2, 0);
  LoadTileResourceAt(&gSubBg2, 0, &stage->introTilemaps[JIMMY_INTRO_FACE]);
  SetSpriteAnimParams(&stage->introHand, stage->topSprites.cells, stage->topSprites.animations, 0);
  stage->introHand.target = STAGE_TOP_OBJ;
  stage->introHand.x = 128;
  stage->introHand.y = 128;
  SetSpriteAnimationIndex(&stage->introHand.image, JIMMY_SEQUENCE_HAND);
  SetControlVisibility(&stage->introHand, 0);
  SetSpriteAnimParams(&stage->introWords, stage->bottomSprites.cells, stage->bottomSprites.animations, 0);
  stage->introWords.target = STAGE_BOTTOM_OBJ;
  stage->introWords.x = 70;
  stage->introWords.y = 130;
  SetSpriteAnimationIndex(&stage->introWords.image, JIMMY_SEQUENCE_ARE);
  SetControlVisibility(&stage->introWords, 0);
  i = 0;
  do {
    StageSprite *note = &JIMMY_LIFE_NOTES(stage)[i];
    SetSpriteAnimParams(&JIMMY_LIFE_NOTES(stage)[i], stage->topSprites.cells, stage->topSprites.animations, 0);
    stage->lifeNotes[i].target = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&note->image, JIMMY_SEQUENCE_NONE);
    SetControlVisibility(&JIMMY_LIFE_NOTES(stage)[i], 0);
    i += 1;
  } while (i < JIMMY_NOTES);
  AddDisplayChild(&stage->play.stepList, &stage->introHand);
  AddDisplayChild(&stage->play.stepList, &stage->introWords);
  j = 0;
  do {
    AddDisplayChild(&stage->play.stepList, &stage->lifeNotes[j]);
    j += 1;
  } while (j < JIMMY_NOTES);
  stage->introStep = JIMMY_INTRO_STEP_FACE;
  PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_INTRO);
}
