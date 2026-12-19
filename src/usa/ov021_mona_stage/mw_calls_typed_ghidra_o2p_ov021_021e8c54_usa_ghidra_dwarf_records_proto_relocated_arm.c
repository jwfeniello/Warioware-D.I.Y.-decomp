/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_SetUp ov021_021e8c54_usa_ghidra_dwarf_records_proto_relocated
#define LoadScreenTilemap target_02009380_a4
#define LoadCanvasCharFileWithFormat target_01ff8540_a4
#define FreeHeapLocked target_0200274c_a1
#define SetRomDirectory target_0200136c_a1
#define LoadScreenSoundGroup target_0200604c_a2
#define LoadCellBankFile target_0200b288_a3
#define LoadAnimationBankFile target_0200b360_a3
#define InitCanvasSurface target_01ff82f0_a3
#define FillCanvas target_01ff8398_a2
#define gSound target_020ca010
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern int LoadCanvasCharFileWithFormat(CanvasSurface *, int, int, int);
extern int SetRomDirectory(char *);
extern int FreeHeapLocked(void *);
extern int LoadScreenSoundGroup(SoundSystem *, int);
extern void *LoadCellBankFile(int *cells, char *file, int);
extern void *LoadAnimationBankFile(int *animations, char *file, int);
extern void InitCanvasSurface(CanvasSurface *, int, unsigned int);
extern void FillCanvas(CanvasSurface *, int);
extern void LoadScreenTilemap(Tilemap *, int, int, int);
extern char gMonaDirectory[], gMonaShopBottomFile[], gMonaShopTopFile[];
extern char gMonaFilmCellsFile[], gMonaFilmAnimationsFile[];
extern char gMonaJungleBottomCharsFile[], gMonaJungleFrameCharsFile[], gMonaJungleTopCharsFile[], gMonaTempleCharsFile[];
extern char gMonaJungleBottomFile[], gMonaJungleFrameFile[], gMonaJungleTopFile[], gMonaTempleFile[];
extern int gMonaTables[], gMonaZoomTopFiles[], gMonaWonBottomFiles[], gMonaWonTopFiles[];
extern int gMonaLostBottomFiles[], gMonaLostTopFiles[], gMonaZoomBottomFiles[];
extern int gMonaWalkBottomFiles[], gMonaWalkTopFiles[], gMonaLightBottomFiles[], gMonaSwayLightFiles[];

/* Hook setUp: loads the tilemaps of every picture of the stage, and the
 * pictures and sprite banks of the film, from the ROM (E/Menu/GPMn). The
 * other pictures are in the overlay. Sound group 0x35 is probably the
 * stage's sounds. The logo of the film turns around the middle of the top
 * screen. */
void MonaStage_SetUp(MonaStage *stage)
{
  int i;

  SetRomDirectory(gMonaDirectory);
  InitCanvasSurface(&stage->blankImage, 1, 1);
  FillCanvas(&stage->blankImage, 0);
  i = 0;
  do {
    LoadScreenTilemap(&stage->walkBottom[i], gMonaWalkBottomFiles[i], 0, 0);
    LoadScreenTilemap(&stage->walkTop[i], gMonaWalkTopFiles[i], 0, 0);
    i = i + 1;
  } while (i < 6);
  i = 0;
  do {
    LoadScreenTilemap(&stage->wonBottom[i], gMonaWonBottomFiles[i], 0, 0);
    LoadScreenTilemap(&stage->wonTop[i], gMonaWonTopFiles[i], 0, 0);
    i = i + 1;
  } while (i < 4);
  i = 0;
  do {
    LoadScreenTilemap(&stage->lostBottom[i], gMonaLostBottomFiles[i], 0, 0);
    LoadScreenTilemap(&stage->lostTop[i], gMonaLostTopFiles[i], 0, 0);
    i = i + 1;
  } while (i < 4);
  i = 0;
  do {
    LoadScreenTilemap(&stage->zoomBottom[i], gMonaZoomBottomFiles[i], 0, 0);
    i = i + 1;
  } while (i < 6);
  i = 0;
  do {
    LoadScreenTilemap(&stage->zoomTop[i], gMonaZoomTopFiles[i], 0, 0);
    i = i + 1;
  } while (i < 4);
  i = 0;
  do {
    LoadScreenTilemap(&stage->lightBottom[i], gMonaLightBottomFiles[i], 0, 0);
    i = i + 1;
  } while (i < 6);
  i = 0;
  do {
    LoadScreenTilemap(&stage->swayLight[i], gMonaSwayLightFiles[i], 0, 0);
    i = i + 1;
  } while (i < 6);
  i = 0;
  do {
    LoadScreenTilemap(&stage->lightTop[i], gMonaTables[i], 0, 0); /* lightTopFiles */
    i = i + 1;
  } while (i < 3);
  LoadScreenTilemap(&stage->shopBottom, (int)gMonaShopBottomFile, 0, 0);
  LoadScreenTilemap(&stage->shopTop, (int)gMonaShopTopFile, 0, 0);
  LoadScreenSoundGroup(&gSound, 0x35);
  if (stage->filmBank.cellsFile != 0) {
    FreeHeapLocked(stage->filmBank.cellsFile);
    stage->filmBank.cellsFile = 0;
  }
  if (stage->filmBank.animationsFile != 0) {
    FreeHeapLocked(stage->filmBank.animationsFile);
    stage->filmBank.animationsFile = 0;
  }
  stage->filmBank.cellsFile = LoadCellBankFile(&stage->filmBank.cells, gMonaFilmCellsFile, 0);
  stage->filmBank.animationsFile = LoadAnimationBankFile(&stage->filmBank.animations, gMonaFilmAnimationsFile, 0);
  LoadCanvasCharFileWithFormat(&stage->jungleImages[0], (int)gMonaJungleBottomCharsFile, 0, 0);
  LoadCanvasCharFileWithFormat(&stage->jungleImages[1], (int)gMonaJungleFrameCharsFile, 0, 0);
  LoadCanvasCharFileWithFormat(&stage->jungleImages[2], (int)gMonaJungleTopCharsFile, 0, 0);
  LoadCanvasCharFileWithFormat(&stage->templeImage, (int)gMonaTempleCharsFile, 0, 0);
  LoadScreenTilemap(&stage->jungleTilemaps[0], (int)gMonaJungleBottomFile, 0, 0);
  LoadScreenTilemap(&stage->jungleTilemaps[1], (int)gMonaJungleFrameFile, 0, 0);
  LoadScreenTilemap(&stage->jungleTilemaps[2], (int)gMonaJungleTopFile, 0, 0);
  LoadScreenTilemap(&stage->templeTilemap, (int)gMonaTempleFile, 0, 0);
  gStageDisplay.sub.affine[1].centerX = 128;
  gStageDisplay.sub.affine[1].centerY = 96;
}
