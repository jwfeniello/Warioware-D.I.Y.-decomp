/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_PrepareSession ov021_021e90e4_usa_ReloadSceneResources
#define LoadTileResourceAt target_02008fac
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define MonaStage_SetUpSession target_021ec50c
#define GetPaletteIndexForTarget target_02007eb0
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/mona_stage.h"

/* The widget list as a C++ class: slot 16 takes a control off the list. */
struct SpriteList {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void remove(StageSprite *);
};
#define SetUpMonaSession MonaStage_SetUpSession
extern "C" {
extern MonaStageTables gMonaTables;
int GetPaletteIndexForTarget(int);
void ReleaseImageBuffer(CanvasSurface *), ReleaseTileBuffer(Tilemap *), SetUpMonaSession(MonaStage *),
    LoadPaletteFromMemory(PaletteBuffer *, int, int, int, int),
    LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(BgLayer *, int, Tilemap *);
}

/* Hook prepareSession: takes the film's sprites off the screen, frees the
 * jungle pictures (the temple stays for the game over), sets the session's
 * sprites up and shows the first picture of the corridor, with the light. */
extern "C" void MonaStage_PrepareSession(MonaStage *stage) {
  for (int i = 0; i < MONA_FILM_SPRITES; i++)
    ((SpriteList *)&stage->play.stepList)->remove(&stage->filmSprites[i]);
  for (int i = 0; i < 3; i++) {
    ReleaseImageBuffer(&stage->jungleImages[i]);
    ReleaseTileBuffer(&stage->jungleTilemaps[i]);
  }
  SetUpMonaSession(stage);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaTables.walkBottomPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaTables.walkTopPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
  LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaTables.walkBottomChars[0], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->walkBottom[0]);
  LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaTables.walkTopChars[0], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->walkTop[0]);
  LoadTileResourceAt(&gMainBg1, 0, &stage->swayLight[0]);
  LoadTileResourceAt(&gSubBg1, 0, &stage->lightTop[2]);
}
