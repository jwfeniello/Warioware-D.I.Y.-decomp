/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDojoVerdict ov004_021e8964_usa_LoadMenuTransitionScreen
#define LoadCharacterGraphicsFile target_020088e0
#define CopyWholeTilemap target_02008fac
#define str_CompanyBDojoBResult0_NCGR_P target_021f0fb4
#define str_CompanyBDojoBResult1_NCGR_P target_021f1094
#define gSound target_020ca010
#define PlayMusicOnce target_02005f30
#define str_Menu_Company target_021f0db8
#define gNoCallback target_020bfc00
#define SetRomDirectory target_0200136c
#define StartDisplayFade target_02012198
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyDojoResult;
extern u8 str_Menu_Company[];   /* "Menu/Company" */
extern u8 str_CompanyBDojoBResult0_NCGR_P[];   /* "CompanyBDojoBResult0.NCGR.P" */
extern u8 str_CompanyBDojoBResult1_NCGR_P[];   /* "CompanyBDojoBResult1.NCGR.P" */
extern u8 gSound[];   /* probably the menu music player */
extern SceneCallback gNoCallback;
void SetRomDirectory(u8 *), LoadCharacterGraphicsFile(int, u8 *, int, int),
    CopyWholeTilemap(BgLayer *, int, CompanyTilemap *),
    StartDisplayFade(SceneFade *, int, int, int, int), PlayMusicOnce(u8 *, int);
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
  SetRomDirectory(str_Menu_Company);
  BgLayer *layers = gBgLayers;
  if (gCompanyDojoResult == COMPANY_DOJO_PASSED) {
    LoadCharacterGraphicsFile(TARGET_SUB_BG1, str_CompanyBDojoBResult0_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(TARGET_MAIN_BG2, str_CompanyBDojoBResult0_NCGR_P, 0, 1);
    CopyWholeTilemap(&layers[SUB_BG1], 0, &s->resultTilemaps[3]);
    CopyWholeTilemap(&layers[MAIN_BG2], 0, &s->resultTilemaps[10]);
    PlayMusicOnce(gSound, COMPANY_SEQ_PASSED);
  } else {
    LoadCharacterGraphicsFile(TARGET_SUB_BG1, str_CompanyBDojoBResult1_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(TARGET_MAIN_BG2, str_CompanyBDojoBResult1_NCGR_P, 0, 1);
    CopyWholeTilemap(&layers[SUB_BG1], 0, &s->resultTilemaps[4]);
    CopyWholeTilemap(&layers[MAIN_BG2], 0, &s->resultTilemaps[11]);
    PlayMusicOnce(gSound, COMPANY_SEQ_FAILED);
  }
  StartDisplayFade(&s->fade, SCENE_FADE_IN, RESULT_FADE_FRAMES, 1, 0);
  s->fade.done = gNoCallback;
}
