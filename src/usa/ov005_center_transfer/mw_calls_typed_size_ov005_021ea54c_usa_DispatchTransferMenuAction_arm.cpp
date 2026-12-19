/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmWfcMenu ov005_021ea54c_usa_DispatchTransferMenuAction
#define gCenterStepOpenWfcService target_02205bc8
#define StartWifiDialogue target_022007c8
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
#define SetSignalShown target_02201bec
#define StartDisplayFade target_02012198
#define SlideToPage target_021fbd50
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepOpenWfcService;
#define kOpenWfcService gCenterStepOpenWfcService  /* 021ea75c */
#define kUnlockWfcMenu gCenterSteps[388]  /* 021ea7c8 */
#define kOpenWfcSettings gCenterSteps[387]  /* 021ea7f0 */
#define kShowFriendRoster gCenterSteps[386]  /* 021f78ac */
extern "C" {
/* StartWfcConnection (0x022007c8), probably: connects (0) or disconnects
 * (1, 2) with Nintendo WFC, then runs `done`, or `failed`. */
void StartWifiDialogue(CenterScene *, SceneCallback done, SceneCallback failed, int mode);
extern unsigned char gSound[];
void ResetMenuSoundState(unsigned char *sound, int frames);
}

/* "OK" in the Wi-Fi menu: the Warehouse and the NinSoft Store connect
 * first; the connection settings are another scene; the friend roster is
 * the next page. */
extern "C" void ConfirmWfcMenu(CenterScene *scene) {
  SceneCallback page;
  switch (scene->wfcChoice) {
  case CENTER_WFC_WAREHOUSE:
  case CENTER_WFC_STORE:
    SetSignalShown(scene, 1, 1);
    StartWifiDialogue(scene, kOpenWfcService, kUnlockWfcMenu, 0);
    return;
  case CENTER_WFC_SETTINGS: {
    scene->fade.engines = GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, CENTER_FADE_FRAMES, 8, 0);
    SceneCallback done = kOpenWfcSettings;
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = done;
    ResetMenuSoundState(gSound, 16);
    return;
  }
  case CENTER_WFC_FRIENDS:
    page = kShowFriendRoster;
    break;
  default:
    return;
  }
  SlideToPage(scene, 0, *(SceneCallback *)&page, 1);
}
