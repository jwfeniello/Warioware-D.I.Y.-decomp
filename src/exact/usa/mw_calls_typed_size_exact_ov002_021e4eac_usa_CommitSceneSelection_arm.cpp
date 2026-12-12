/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSceneSelection_021e4eac ov002_021e4eac_usa_CommitSceneSelection
#define gSaveManager target_021a2d24
#define gKeyInput target_020c975c
#define gEditLock target_021a2c24
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define SetSceneDirtyFlag target_020022b0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[], target_021a5d24[], target_020c0b54;
struct G{u8 p[0x78];u8 f;};extern G gKeyInput;
extern int gEditLock, target_021a2c04, target_021a2c90, target_021a2ca0;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), SetSceneDirtyFlag(void *);
}

extern "C" void CommitSceneSelection_021e4eac(u8 *s) {
  CloseSceneFileAndWaitDevice(gSaveManager, target_021a5d24);
  SetSceneDirtyFlag(*(void **)(s + 16));
  int mode = gEditLock;
  int id = target_021a2c04;
  target_021a2c90 = id;
  target_021a2ca0 = 0;
  target_020c0b54 = 0;
  if (mode == 3)
    gKeyInput.f = 1;
}