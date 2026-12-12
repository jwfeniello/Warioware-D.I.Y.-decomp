/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuSelectionDetail ov002_021e4bc8_usa_StartMenuSelectionDetail
#define RequestSceneMode target_02002298
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define CommitSaveWithWorkerSync target_0202c25c
#define ResetScriptSceneGlobals target_021ec758
#define GetMenuDetailEntryPrimary target_0202a630
#define GetMenuDetailEntrySecondary target_0202a66c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a4d24[], target_021a5d24[], target_021a2d24[],
    target_021cad24[];
extern int target_021a2c04, target_021a2c24;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), CommitSaveWithWorkerSync(u8 *),
    RequestSceneMode(void *, int);
}
extern "C" {
extern int target_021a2c6c, target_021a2c70;
void ResetScriptSceneGlobals(u8 *);
int GetMenuDetailEntryPrimary(u8 *, int, int), GetMenuDetailEntrySecondary(u8 *, int, int);
}

extern "C" void StartMenuSelectionDetail(u8 *scene) {
  u8 *data = target_021a2d24 + 12288;
  CloseSceneFileAndWaitDevice(target_021a2d24, data);
  *(u8 **)(target_021cad24 + 0xb2c) = data;
  if (target_021cad24[0xb08])
    CommitSaveWithWorkerSync(target_021a2d24);
  switch (target_021a2c04) {
  case 0:
  default:
    RequestSceneMode(*(void **)(scene + 16), 19);
    {
      ResetScriptSceneGlobals(scene);
      int selected;
      int index = *(int *)(scene + 0x2dc48);
      switch (*(int *)(target_021cad24 + 0xb10)) {
      case 0:
        selected = GetMenuDetailEntryPrimary(target_021a2d24, 0, index);
        break;
      case 1:
      default:
        selected = GetMenuDetailEntrySecondary(target_021a2d24, 0, index);
        break;
      }
      target_021a2c6c = selected;
      target_021a2c70 = 3;
    }
    break;
  case 1:
    RequestSceneMode(*(void **)(scene + 16), 25);
    break;
  case 2:
    RequestSceneMode(*(void **)(scene + 16), 27);
    break;
  }
  target_021a2c24 = 1;
}
