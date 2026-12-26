#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepDoNothing;
#define kResumeConnectMenu gCenterSteps2[41]  /* 021e506c */
#define kCenterStep237_Wait gCenterStepDoNothing  /* 021e51ec */
#define kOpenWiiMenu gCenterSteps2[39]  /* 021e51f0 */
extern "C" {
extern unsigned ShowWiiFound_bss_021a59e8;           /* SaveRecord.wiiConnections of the current save */
extern unsigned char gSaveManagerHigh[];
}

/* "Found a Wii!" The save counts it (up to 9999); "OK" opens the Wii menu. */
extern "C" void ShowWiiFound(CenterScene *scene) {
  WatchLink(scene, 1, 1, kResumeConnectMenu);
  StartLinkStep(scene, kCenterStep237_Wait);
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
