/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDojoVerdict ov004_021e8964_usa_LoadMenuTransitionScreen
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define StartScreenFadeOnce target_02005f30
#define gNoCallback target_020bfc00
#define LoadTwoResources target_0200136c
#define ShowControlWithParams target_02012198
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyDojoResult;
extern u8 target_021f0db8[];   /* "Menu/Company" */
extern u8 target_021f0fb4[];   /* "CompanyBDojoBResult0.NCGR.P" */
extern u8 target_021f1094[];   /* "CompanyBDojoBResult1.NCGR.P" */
extern u8 target_020ca010[];   /* probably the menu music player */
extern SceneCallback gNoCallback;
void LoadTwoResources(u8 *), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadTileResourceAt(BgLayer *, int, CompanyTilemap *),
    ShowControlWithParams(SceneFade *, int, int, int, int), StartScreenFadeOnce(u8 *, int);
}

#define TARGET_MAIN_BG2 (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
#define TARGET_SUB_BG1 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1)
#define SUB_BG1 5                  /* gBgLayers[5] */
#define MAIN_BG2 2
#define RESULT_FADE_FRAMES 12

/* The result room's verdict (COMPANY_CALLBACK_SHOW_RESULT, 100 frames
 * into the room): the passed or not-passed graphics (Result0 or Result1)
 * on sub BG1 and main BG2 with their tilemaps (resultTilemaps[3]/[10] or
 * [4]/[11]), the matching sound, and a fade in. */
extern "C" void ShowDojoVerdict(CompanyScene *s) {
  LoadTwoResources(target_021f0db8);
  BgLayer *layers = gBgLayers;
  if (gCompanyDojoResult == COMPANY_DOJO_PASSED) {
    LoadCharacterGraphicsFile(TARGET_SUB_BG1, target_021f0fb4, 0, 1);
    LoadCharacterGraphicsFile(TARGET_MAIN_BG2, target_021f0fb4, 0, 1);
    LoadTileResourceAt(&layers[SUB_BG1], 0, &s->resultTilemaps[3]);
    LoadTileResourceAt(&layers[MAIN_BG2], 0, &s->resultTilemaps[10]);
    StartScreenFadeOnce(target_020ca010, COMPANY_SEQ_PASSED);
  } else {
    LoadCharacterGraphicsFile(TARGET_SUB_BG1, target_021f1094, 0, 1);
    LoadCharacterGraphicsFile(TARGET_MAIN_BG2, target_021f1094, 0, 1);
    LoadTileResourceAt(&layers[SUB_BG1], 0, &s->resultTilemaps[4]);
    LoadTileResourceAt(&layers[MAIN_BG2], 0, &s->resultTilemaps[11]);
    StartScreenFadeOnce(target_020ca010, COMPANY_SEQ_FAILED);
  }
  ShowControlWithParams(&s->fade, SCENE_FADE_IN, RESULT_FADE_FRAMES, 1, 0);
  s->fade.done = gNoCallback;
}
