/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunSceneLoop main_02027d34_usa_RunSceneLoop
#define gScreens target_020c94f4
#define gKeyInput target_020c975c
#define gOamSystem target_021a0b70
#define GetTransferContext_020263a8 target_020263a8
#define gMpMgr target_021a2b34
#define OS_WaitVBlankIntr target_02094be8
#define MI_StopDma target_0209528c
#define ApplyDisplaySettings target_02003e9c
#define gBackupDevice target_0219f920
#define gDmaQueue target_020c88a4
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define IsLidOrWorkerIdle target_02007558
#define ShutdownGameSystems target_02027ed0
#define InitGameSystems target_02027f3c
#define Transfer_Call02020fe4_020263c8 target_020263c8
#define RunPendingDmaFill target_02004d94
#define ProcessDmaQueue target_020029a0
#define CopyPalettesToVram target_02007e4c
#define UploadBgLayers target_02009c10
#define ApplyOamAndFlushImageUploads target_0200ad84
#define FlushSpriteImageUploads target_0200aeac
#define ResetOamManagers target_0200afa8
#define RunSceneLoopStep target_02004e3c
#define CallUpdateChannelState target_0201dc48
#define UpdateLidState target_020269c0
#define UpdateTouchSamples target_02005070
#define UpdateSoundVolumeFade target_02005ec8
#define gTouchInput target_020c97d8
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;

/* CGameApp (GameApp) with the virtual slots the loop calls. */
struct App {
  virtual void slot0();
  virtual void slot1();
  virtual void start();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void update(int);        /* slot 8, AdvanceSceneFrame */
  virtual void slot9();
  virtual void slot10();
  virtual void draw();             /* slot 11 */
  u8 pad4[0x1D - 0x4];
  u8 frameReady;                   /* 0x1D GameApp.frameReady */
  u8 resetEnabled;                 /* 0x1E */
};
extern "C" {
extern LidHolder target_021a2b3c;  /* gLid */
extern u8 gScreens[], gKeyInput[], gBackupDevice[],
    gDmaQueue[], gPalettes[], gBgLayers[], gOamSystem[];
extern void *gMpMgr;      /* the wireless session object CMpMgr (wwdiy/multiplayer.h) */
void OS_WaitVBlankIntr(), MI_StopDma(int), ApplyDisplaySettings(void *),
    IsLidOrWorkerIdle(void *), ShutdownGameSystems(App *),
    InitGameSystems(App *, int);
void *GetTransferContext_020263a8();
void Transfer_Call02020fe4_020263c8(void *), RunPendingDmaFill(void *), ProcessDmaQueue(void *),
    CopyPalettesToVram(void *), UploadBgLayers(void *), ApplyOamAndFlushImageUploads(void *),
    FlushSpriteImageUploads(void *), ResetOamManagers(void *), RunSceneLoopStep(void *),
    CallUpdateChannelState(void *), UpdateLidState(void *), UpdateTouchSamples(void *),
    UpdateSoundVolumeFade(void *);
}

/* The game's main loop; never returns. Each frame:
 * - the soft reset: with L + R + START + SELECT held while the lid code
 *   allows it (canSuspend, screens on) and the app allows it, the screens
 *   fade to black (brightness -16 on both), DMA 0 and 1 stop after the
 *   VBlank, the card work finishes and the game systems restart;
 * - the app's update (skipped while the screens are off and
 *   pauseWhenOff is set) and draw, and one request to the Wi-Fi worker
 *   when it exists (GetTransferContext_020263a8, RequestWorkerUpdate);
 * - after the VBlank: display registers, DMA queue, palettes, BG buffers,
 *   OAM and sprite image uploads, keys, the wireless session, the lid,
 *   touch samples and the sound volume fade. */
extern "C" void RunSceneLoop(App *app) {
  for (;;) {
    if (target_021a2b3c.lid.canSuspend && !target_021a2b3c.lid.screensOff &&
        app->resetEnabled && (*(int *)gKeyInput & SCENE_RESET_KEYS) == SCENE_RESET_KEYS) {
      *(volatile u8 *)(gKeyInput + 0x78) = 1; /* meaning unknown */
      /* Both screens black (master brightness -16). The retail code
       * writes the main one through a volatile access. */
      *(volatile int *)&((DisplaySettings *)gScreens)->main.brightness = -16;
      ((DisplaySettings *)gScreens)->sub.brightness = -16;
      OS_WaitVBlankIntr();
      MI_StopDma(0);
      MI_StopDma(1);
      ApplyDisplaySettings(gScreens);
      IsLidOrWorkerIdle(gBackupDevice);
      ShutdownGameSystems(app);
      InitGameSystems(app, 0);
    }
    if (!target_021a2b3c.lid.screensOff || !target_021a2b3c.lid.pauseWhenOff)
      app->update(SCENE_FRAME_TIME);
    app->draw();
    if (GetTransferContext_020263a8()) {
      Transfer_Call02020fe4_020263c8(GetTransferContext_020263a8());
    }
    app->frameReady = 1;
    OS_WaitVBlankIntr();
    RunPendingDmaFill(gScreens);
    ApplyDisplaySettings(gScreens);
    ProcessDmaQueue(gDmaQueue);
    CopyPalettesToVram(gPalettes);
    UploadBgLayers(gBgLayers);
    ApplyOamAndFlushImageUploads(gOamSystem);
    FlushSpriteImageUploads(gOamSystem);
    ResetOamManagers(gOamSystem);
    RunSceneLoopStep(gKeyInput);
    if (gMpMgr)
      CallUpdateChannelState(gMpMgr);
    UpdateLidState(&target_021a2b3c);
    UpdateTouchSamples(&gTouchInput);
    UpdateSoundVolumeFade(&gSound);
  }
}
