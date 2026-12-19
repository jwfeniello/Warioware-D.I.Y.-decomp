/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_StartFilm ov021_021ebbb4_usa_InitializeAffineSceneIntro
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadPaletteFile target_02007a58
#define FX_SinCosTable_ target_020ba9c0
#define LoadCharacterGraphicsFile target_020088e0
#define SetTilemapFormatAndSize target_02008ddc
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define FX_Inv target_0208f6e8
#define SetRomDirectory target_0200136c
#define LoadObjCharFile target_0200aff0
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
extern char gMonaDirectory[], gMonaFilmPaletteFile[], gMonaFarBottomCharsFile[], gMonaFarTopCharsFile[],
    gMonaLogoCharsFile[], gMonaFilmSpriteCharsFile[], gMonaFarBottomFile[], gMonaFarTopFile[], gMonaLogoFile[];
extern short FX_SinCosTable_[];            /* sine, cosine; 4096 angles */
int GetPaletteIndexForTarget(int), FX_Inv(int);
void SetRomDirectory(char *), LoadPaletteFile(PaletteBuffer *, char *, int),
    LoadCharacterGraphicsFile(int, char *, int, int),
    LoadObjCharFile(int, char *, int, int), SetTilemapFormatAndSize(BgLayer *, int, int),
    LoadScreenTilemap(BgLayer *, char *, int, int),
    SetSpriteAnimParams(StageSprite *, int, int, int), SetControlVisibility(StageSprite *, int),
    SetSpriteAnimationIndex(SpriteImage *, int), AddDisplayChild(PlayList *, StageSprite *),
    PlaySoundIfEnabled(u8 *, int), PlaySoundEffect(u8 *, int);
}

#define SET_PRIORITY(sprite, n) \
  (sprite).image.attributes = (u16)(((sprite).image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(n))

/* Starts the opening film, for the hook startIntro: the jungle from afar
 * with the two explorers as dots, the logo on sub BG3 (an affine BG, at
 * first turned and small), and the sprites of the later steps hidden. */
extern "C" void MonaStage_StartFilm(MonaStage *stage) {
  int i;
  int j;
  StageSprite *sprites;

  SetRomDirectory(gMonaDirectory);
  gStageDisplay.subBgMode = 1;
  gStageDisplay.main.layers = SCREEN_LAYER_BG0 | STAGE_LAYER_BG2 | STAGE_LAYER_BG3 | STAGE_LAYER_OBJ;
  gStageDisplay.sub.layers = SCREEN_LAYER_BG0 | STAGE_LAYER_BG2 | STAGE_LAYER_BG3 | STAGE_LAYER_OBJ;
  gStageDisplay.main.bg2.charBase = 4;
  gStageDisplay.sub.bg2.charBase = 4;
  gStageDisplay.main.brightness = 0;
  gStageDisplay.sub.brightness = 0;
  gStageDisplay.main.priority[0] = 0;
  gStageDisplay.main.priority[2] = 2;
  gStageDisplay.main.priority[3] = 3;
  gStageDisplay.sub.priority[0] = 0;
  gStageDisplay.sub.priority[2] = 2;
  gStageDisplay.sub.priority[3] = 1;
  gStageDisplay.main.bg2.textSize = 2;
  gStageDisplay.main.bg3.textSize = 0;
  gStageDisplay.sub.bg2.textSize = 2;
  gStageDisplay.sub.bg3.affineSize = 1;
  LoadPaletteFile(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(STAGE_PALETTE(STAGE_TOP_BG), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(STAGE_PALETTE(STAGE_TOP_OBJ), gMonaFilmPaletteFile, 0);
  LoadCharacterGraphicsFile(STAGE_BOTTOM_BG | 2, gMonaFarBottomCharsFile, 0, 0);
  LoadCharacterGraphicsFile(STAGE_TOP_BG | 2, gMonaFarTopCharsFile, 0, 0);
  LoadCharacterGraphicsFile(STAGE_TOP_BG | 3, gMonaLogoCharsFile, 0, 0);
  LoadObjCharFile(GRAPHICS_ENGINE_MASK, gMonaFilmSpriteCharsFile, 0, 0);
  SetTilemapFormatAndSize(&gMainBg2, TILEMAP_SIZE_32x64, TILEMAP_TEXT);
  SetTilemapFormatAndSize(&gSubBg2, TILEMAP_SIZE_32x64, TILEMAP_TEXT);
  SetTilemapFormatAndSize(&gSubBg3, TILEMAP_SIZE_32x32, TILEMAP_AFFINE);
  LoadScreenTilemap(&gMainBg2, gMonaFarBottomFile, 0, 0);
  LoadScreenTilemap(&gSubBg2, gMonaFarTopFile, 0, 0);
  LoadScreenTilemap(&gSubBg3, gMonaLogoFile, 0, 0);
  j = 0;
  gBgLayers[2].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  sprites = stage->filmSprites;
  do {
    SetSpriteAnimParams(&sprites[j], stage->filmBank.cells, stage->filmBank.animations, 0);
    stage->filmSprites[j].target = STAGE_BOTTOM_OBJ;
    SetControlVisibility(&sprites[j], 0);
    j += 1;
  } while (j < MONA_FILM_SPRITES);
  SetSpriteAnimationIndex(&stage->filmSprites[0].image, MONA_FILM_SEQUENCE_FAR);
  stage->filmSprites[0].x = 130;
  stage->filmSprites[0].y = 135;
  SetSpriteAnimationIndex(&stage->filmSprites[1].image, MONA_FILM_SEQUENCE_MONA);
  stage->filmSprites[1].x = 177;
  stage->filmSprites[1].y = 139;
  stage->filmSprites[1].target = STAGE_TOP_OBJ;
  SET_PRIORITY(stage->filmSprites[1], 2);
  SetSpriteAnimationIndex(&stage->filmSprites[2].image, MONA_FILM_SEQUENCE_LEGS);
  stage->filmSprites[2].x = 177;
  stage->filmSprites[2].y = 64;
  SET_PRIORITY(stage->filmSprites[2], 3);
  SetSpriteAnimationIndex(&stage->filmSprites[3].image, MONA_FILM_SEQUENCE_CAMERAMAN);
  stage->filmSprites[3].x = 80;
  stage->filmSprites[3].y = 64;
  SET_PRIORITY(stage->filmSprites[3], 3);
  SetSpriteAnimationIndex(&stage->filmSprites[4].image, MONA_FILM_SEQUENCE_FOUND);
  stage->filmSprites[4].x = 72;
  stage->filmSprites[4].y = 72;
  stage->filmSprites[4].target = STAGE_TOP_OBJ;
  SetSpriteAnimationIndex(&stage->filmSprites[5].image, MONA_FILM_SEQUENCE_WALK);
  stage->filmSprites[5].x = 128;
  stage->filmSprites[5].y = 217;
  i = 0;
  SET_PRIORITY(stage->filmSprites[5], 2);
  do {
    AddDisplayChild(&stage->play.stepList, &stage->filmSprites[i]);
    i += 1;
  } while (i < MONA_FILM_SPRITES);
  /* The logo's first matrix: 880 degrees, at 1 / 2.8 of its size. */
  int angle = (int)(880.f * (65536.f / 360.f));
  int entry = ((angle % 65536) >> 4) * 2;
  int scale = FX_Inv(0x2ccc);
  int sine = (FX_SinCosTable_[entry] * scale) >> 12;
  gStageDisplay.sub.affine[1].matrix[0] = ((FX_SinCosTable_[entry + 1] * scale) >> 12);
  gStageDisplay.sub.affine[1].matrix[1] = sine;
  gStageDisplay.sub.affine[1].matrix[2] = (int)(0 - sine);
  gStageDisplay.sub.affine[1].matrix[3] = ((FX_SinCosTable_[entry + 1] * scale) >> 12);
  stage->filmStep = MONA_FILM_LOGO;
  stage->gateTick = 0;
  PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_FILM);
  PlaySoundEffect(stage->sound, MONA_SOUND_FILM);
}
