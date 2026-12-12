/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSelectedMenuSequence ov002_021e4b24_usa_StartSelectedMenuSequence
#define RequestSceneMode target_02002298
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define CommitSaveWithWorkerSync target_0202c25c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a4d24[], target_021a5d24[], target_021a2d24[],
    target_021cad24[];
extern int target_021a2c04, target_021a2c24;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), CommitSaveWithWorkerSync(u8 *),
    RequestSceneMode(void *, int);
}

extern "C" void StartSelectedMenuSequence(u8 *scene) {
  u8 *data = target_021a2d24 + 12288;
  CloseSceneFileAndWaitDevice(target_021a2d24, data);
  *(u8 **)(target_021cad24 + 0xb2c) = data;
  if (target_021cad24[0xb08])
    CommitSaveWithWorkerSync(target_021a2d24);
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
  target_021a2c24 = 1;
}
