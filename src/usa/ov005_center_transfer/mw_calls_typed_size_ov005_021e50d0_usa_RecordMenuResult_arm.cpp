/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWiiFound ov005_021e50d0_usa_RecordMenuResult
#define gCenterStepDoNothing target_02205708
#define ShowWiiFound_bss_021a59e8 target_021a59e8
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define WatchLink target_021fff34
#define StartLinkStep target_021fc26c
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
#define StopSoundEffect target_02005bb0
#define WriteSaveAndWait target_0202c25c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepDoNothing;
#define kResumeConnectMenu gCenterSteps2[41]  /* 021e506c */
#define kDoNothing_021e51ec gCenterStepDoNothing  /* 021e51ec */
#define kOpenWiiMenu gCenterSteps2[39]  /* 021e51f0 */
extern "C" {
extern unsigned ShowWiiFound_bss_021a59e8;           /* SaveRecord.wiiConnections of the current save */
extern unsigned char gSaveManagerHigh[], gSaveManager[];
}

/* "Found a Wii!" The save counts it (up to 9999); "OK" opens the Wii menu. */
extern "C" void ShowWiiFound(CenterScene *scene) {
  WatchLink(scene, 1, 1, kResumeConnectMenu);
  StartLinkStep(scene, kDoNothing_021e51ec);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x96)), &scene->control28610,
                         &scene->baseWindow1);
  SceneCallback onOk = kOpenWiiMenu;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
  StopSoundEffect(scene->soundA, CENTER_SOUND_STOP_FRAMES);
  {
    unsigned maximum = 9999;
    unsigned *const counter = &ShowWiiFound_bss_021a59e8;
    unsigned next;
    next = ++*counter;
    if (next > maximum)
      *counter = maximum;
  }
  gSaveManagerHigh[0xb08] = 1;             /* the save has to be written */
  WriteSaveAndWait(gSaveManager);
}
