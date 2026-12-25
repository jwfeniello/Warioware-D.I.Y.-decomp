#include "wwdiy/mona_stage.h"

extern "C" {
extern char gMonaDirectory[], gMonaFilmPaletteFile[], gMonaFarBottomCharsFile[], gMonaFarTopCharsFile[],
    gMonaLogoCharsFile[], gMonaFilmSpriteCharsFile[], gMonaFarBottomFile[], gMonaFarTopFile[], gMonaLogoFile[];
extern short FX_SinCosTable_[];            /* sine, cosine; 4096 angles */
int GetPaletteIndexForTarget(int target);
int FX_Inv(int);
void SetRomDirectory(char *);
/* The result is not used; with void the compiler puts the code together
 * differently. */
int LoadPaletteFile(PaletteBuffer *, char *, int);
void LoadCharacterGraphicsFile(int target, char *, int, int);
void LoadObjCharFile(int target, char *, int, int);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void LoadScreenTilemap(BgLayer *, char *, int, int);
void SetSpriteAnimParams(StageSprite *, int cells, int animations, int);
void SetControlVisibility(StageSprite *, int);
void SetSpriteAnimationIndex(SpriteImage *, short);
int AddDisplayChild(PlayList *, StageSprite *);
void PlaySoundIfEnabled(u8 *, int);
void PlaySoundEffect(u8 *, int);
}

#define SET_PRIORITY(sprite, n) \
  (sprite).image.attributes = (u16)(((sprite).image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(n))

static inline PaletteBuffer *PaletteAt(int index) {
  return &gPalettes[index];
}
#define PALETTE_FOR(target) PaletteAt(GetPaletteIndexForTarget(target))

/* Starts the opening film, for the hook startIntro: the jungle from afar
 * with the two explorers as dots, the logo on sub BG3 (an affine BG, at
 * first turned and small), and the sprites of the later steps hidden. */
extern "C" void MonaStage_StartFilm(MonaStage *stage) {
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
  LoadPaletteFile(PALETTE_FOR(STAGE_BOTTOM_BG), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(PALETTE_FOR(STAGE_TOP_BG), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(PALETTE_FOR(STAGE_BOTTOM_OBJ), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(PALETTE_FOR(STAGE_TOP_OBJ), gMonaFilmPaletteFile, 0);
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
  gBgLayers[2].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  for (int i = 0; i < MONA_FILM_SPRITES; i++) {
    SetSpriteAnimParams(&stage->filmSprites[i], stage->filmBank.cells, stage->filmBank.animations, 0);
    stage->filmSprites[i].target = STAGE_BOTTOM_OBJ;
    SetControlVisibility(&stage->filmSprites[i], 0);
  }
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
  SET_PRIORITY(stage->filmSprites[5], 2);
  for (int i = 0; i < MONA_FILM_SPRITES; i++)
    AddDisplayChild(&stage->play.stepList, &stage->filmSprites[i]);
  /* The logo's first matrix, as MonaStage_UpdateFilm makes it for tick 0:
   * turned by 880 degrees (0x10000 is a full turn), at 1 / 2.8 of its size. */
  int angle = 0x271c7;
  angle = angle % 0x10000;
  int entry = (angle >> 4) * 2;
  int inverse = FX_Inv(0x2ccc);
  int tableCosine = FX_SinCosTable_[entry + 1];
  int tableSine = FX_SinCosTable_[entry];
  int cosine = (tableCosine * inverse) >> 12;
  int sine = (tableSine * inverse) >> 12;
  gStageDisplay.sub.affine[1].matrix[0] = cosine;
  gStageDisplay.sub.affine[1].matrix[1] = sine;
  gStageDisplay.sub.affine[1].matrix[2] = -sine;
  gStageDisplay.sub.affine[1].matrix[3] = cosine;
  stage->filmStep = MONA_FILM_LOGO;
  stage->gateTick = 0;
  PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_FILM);
  PlaySoundEffect(stage->sound, MONA_SOUND_FILM);
}
