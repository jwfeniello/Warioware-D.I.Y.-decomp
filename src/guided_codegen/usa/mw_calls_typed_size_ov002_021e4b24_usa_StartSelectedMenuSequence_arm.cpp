/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSelectedMenuSequence ov002_021e4b24_usa_StartSelectedMenuSequence
#define gSaveManager target_021a2d24
#define RequestSceneMode target_02002298
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define CommitSaveWithWorkerSync target_0202c25c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a4d24[], target_021a5d24[], gSaveManager[],
    gSaveManagerHigh[];
extern int target_021a2c04, gEditLock;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), CommitSaveWithWorkerSync(u8 *),
    RequestSceneMode(void *, int);
}

extern "C" void StartSelectedMenuSequence(u8 *scene) {
  u8 *data = gSaveManager + 12288;
  CloseSceneFileAndWaitDevice(gSaveManager, data);
  *(u8 **)(gSaveManagerHigh + 0xb2c) = data;
  if (gSaveManagerHigh[0xb08])
    CommitSaveWithWorkerSync(gSaveManager);
  switch (target_021a2c04) {
  case 0:
  default:
    RequestSceneMode(*(void **)(scene + 16), 10);
    break;
  case 1:
    RequestSceneMode(*(void **)(scene + 16), 16);
    break;
  case 2:
    RequestSceneMode(*(void **)(scene + 16), 18);
    break;
  }
  gEditLock = 1;
}
