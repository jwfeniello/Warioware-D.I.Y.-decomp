/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunSceneLoop main_02027d34_usa_RunSceneLoop
#define gScreens target_020c94f4
#define gKeyInput target_020c975c
#define OS_WaitVBlankIntr target_02094be8
#define MI_StopDma target_0209528c
#define ApplyDisplaySettings target_02003e9c
#define GetTransferContext_020263a8 target_020263a8
#define gBackupDevice target_0219f920
#define gDmaQueue target_020c88a4
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gTouchInput target_020c97d8
#define IsLidOrWorkerIdle target_02007558
#define ShutdownGameSystems target_02027ed0
#define InitGameSystems target_02027f3c
#define Transfer_Call02020fe4_020263c8 target_020263c8
#define RunPendingDmaFill target_02004d94
#define ProcessDmaQueue target_020029a0
#define FreeSceneResourceSlots target_02007e4c
#define UpdateSubScreenBgBuffers target_02009c10
#define ApplyOamAndFlushImageUploads target_0200ad84
#define FlushSpriteImageUploads target_0200aeac
#define InitializeRecordPairs target_0200afa8
#define RunSceneLoopStep target_02004e3c
#define CallUpdateChannelState target_0201dc48
#define UpdateLidState target_020269c0
#define UpdateTouchSamples target_02005070
#define UpdateSoundVolumeFade target_02005ec8
/* NAMES END */
typedef unsigned char u8;
struct SceneLoop;
struct SceneLoop {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void update(int);
  virtual void slot9();
  virtual void slot10();
  virtual void draw();
  u8 data[0x19];
  u8 needsService;
  u8 resetEnabled;
};
struct RuntimeFlags {
  u8 unused[4], active;
  unsigned char low : 2, reset : 1, middle : 4, paused : 1;
};
extern "C" {
extern RuntimeFlags target_021a2b3c;
extern u8 gScreens[], gKeyInput[], gBackupDevice[],
    gDmaQueue[], gPalettes[], gBgLayers[], target_021a0b70[],
    gTouchInput[], target_020ca010[];
extern void *target_021a2b34;
void OS_WaitVBlankIntr(), MI_StopDma(int), ApplyDisplaySettings(void *),
    IsLidOrWorkerIdle(void *), ShutdownGameSystems(SceneLoop *),
    InitGameSystems(SceneLoop *, int);
void *GetTransferContext_020263a8();
void Transfer_Call02020fe4_020263c8(void *), RunPendingDmaFill(void *), ProcessDmaQueue(void *),
    FreeSceneResourceSlots(void *), UpdateSubScreenBgBuffers(void *), ApplyOamAndFlushImageUploads(void *),
    FlushSpriteImageUploads(void *), InitializeRecordPairs(void *), RunSceneLoopStep(void *),
    CallUpdateChannelState(void *), UpdateLidState(void *), UpdateTouchSamples(void *),
    UpdateSoundVolumeFade(void *);
}

extern "C" void RunSceneLoop(SceneLoop *scene) {
  enum { ResetButtons = 0x30c, OneFrame = 1 << 12 };
  for (;;) {
    if (target_021a2b3c.reset && !target_021a2b3c.active &&
        scene->resetEnabled && (*(int *)gKeyInput & ResetButtons) == ResetButtons) {
      *(volatile u8 *)(gKeyInput + 0x78) = 1;
      *(volatile int *)(gScreens + 0xc) = -16;
      *(int *)(gScreens + 0x134) = -16;
      // Wait for VBlank before stopping DMA on channels 0 and 1.
      OS_WaitVBlankIntr();
      MI_StopDma(0);
      MI_StopDma(1);
      ApplyDisplaySettings(gScreens);
      IsLidOrWorkerIdle(gBackupDevice);
      ShutdownGameSystems(scene);
      InitGameSystems(scene, 0);
    }
    if (!target_021a2b3c.active || !target_021a2b3c.paused)
      scene->update(OneFrame);
    // Drawing and frame services also run while scene updates are paused.
    scene->draw();
    if (GetTransferContext_020263a8()) {
      Transfer_Call02020fe4_020263c8(GetTransferContext_020263a8());
    }
    // Synchronize display, palette, background and sprite updates to VBlank.
    scene->needsService = 1;
    OS_WaitVBlankIntr();
    RunPendingDmaFill(gScreens);
    ApplyDisplaySettings(gScreens);
    ProcessDmaQueue(gDmaQueue);
    FreeSceneResourceSlots(gPalettes);
    UpdateSubScreenBgBuffers(gBgLayers);
    ApplyOamAndFlushImageUploads(target_021a0b70);
    FlushSpriteImageUploads(target_021a0b70);
    InitializeRecordPairs(target_021a0b70);
    RunSceneLoopStep(gKeyInput);
    if (target_021a2b34)
      CallUpdateChannelState(target_021a2b34);
    UpdateLidState(&target_021a2b3c);  // Update the lid state.
    UpdateTouchSamples(gTouchInput);
    UpdateSoundVolumeFade(target_020ca010);  // Advance the sound volume fade.
  }
}
