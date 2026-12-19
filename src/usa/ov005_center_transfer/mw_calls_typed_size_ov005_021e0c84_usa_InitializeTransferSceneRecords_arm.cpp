/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeTransferSceneRecords ov005_021e0c84_usa_InitializeTransferSceneRecords
#define MemCopyAsm target_020956d8
#define gNoCallback target_020bfc00
#define gGameApp target_021a2cd4
#define gSaveRecord2000 target_021a4d24
#define InitScene_021e1134 target_021e1134
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPanelCallback target_021fbcd8
#define SetUpTransferModeControls target_021e3f78
#define StartTransferPromptAnimation target_02202800
/* NAMES END */
typedef unsigned char u8;
struct Scene;
typedef void (Scene::*Action)();
extern "C" {
extern int target_020c0b78, target_021a2b80, target_021a2bd0, target_021a2b84,
    target_021a2bc8;
extern Action target_02206248, gNoCallback;
extern u8 gGameApp[], target_021a2b5f, target_021a2b65, *target_021a2b90,
    target_021a2d80[], target_021a2dc0[], target_021a2dcc[], target_021a3024[],
    gSaveRecord2000[];
void MemCopyAsm(u8 *, u8 *, unsigned), InitScene_021e1134(u8 *),
    ConfigureTransferSceneLayers(u8 *, int), ShowTransferModePanelLayout(u8 *, int),
    SetTransferPanelCallback(u8 *, Action, int), SetUpTransferModeControls(u8 *, int),
    StartTransferPromptAnimation(u8 *, Action);
}

extern "C" void InitializeTransferSceneRecords(u8 *scene) {
  target_020c0b78 = 3;
  gGameApp[30] = 0;
  target_021a2b80 = 0;
  target_021a2bd0 = 0;
  target_021a2b84 = 0;
  target_021a2bc8 = 0;
  target_021a2b5f = 0;
  target_021a2b65 = 0;
  MemCopyAsm(target_021a2d80, target_021a2b90 + 28, 64);
  MemCopyAsm(target_021a2dc0, target_021a2b90 + 104, 12);
  MemCopyAsm(target_021a2dcc, target_021a2b90 + 140, 600);
  MemCopyAsm(target_021a3024, target_021a2b90 + 740, 950);
  for (unsigned i = 0; i < 50; ++i)
    target_021a2b90[i * 19 + 0x2f6] = 0;
  InitScene_021e1134(scene);
  *(int *)(scene + 0x28d14) = 3;
  ConfigureTransferSceneLayers(scene, 1);
  ShowTransferModePanelLayout(scene, 2);
  *(int *)(scene + 0x25e4) = 1;
  SetTransferPanelCallback(scene, target_02206248, 1);
  if (gSaveRecord2000[0xb1f] != 2)
    SetUpTransferModeControls(scene, 1);
  StartTransferPromptAnimation(scene, gNoCallback);
}
