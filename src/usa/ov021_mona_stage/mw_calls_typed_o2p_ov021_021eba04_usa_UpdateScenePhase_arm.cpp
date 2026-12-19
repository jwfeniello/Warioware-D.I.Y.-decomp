/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_IsSessionIntroDone ov021_021eba04_usa_UpdateScenePhase
#define SetControlVisibility target_0200ea20
#define ConfigureSceneBackgroundBanks target_021ece94
#define UpdateStageLayerBlendAndVisibility target_021ed0b4
#define SetLayerBlendAlpha target_021ed220
#define LoadPhaseMeterTiles target_021ed160
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern int target_021ed34c[];
void SetControlVisibility(u8 *, int), ConfigureSceneBackgroundBanks(u8 *),
    UpdateStageLayerBlendAndVisibility(u8 *, u8 *, int), SetLayerBlendAlpha(u8 *, int),
    LoadPhaseMeterTiles(u8 *, int);
}
extern "C" int MonaStage_IsSessionIntroDone(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame + 660 >= target_021ed34c[(*(int *)(scene + 0x461a4))] &&
      (*(int *)(scene + 0x461a4)) < 6) {
    ++(*(int *)(scene + 0x461a4));
    switch ((*(int *)(scene + 0x461a4))) {
    case 5:
      SetControlVisibility(scene + 0x44c88, 0);
      SetControlVisibility(scene + 0x44df8, 0);
      ConfigureSceneBackgroundBanks(scene);
      break;
    case 6:
      break;
    }
  }
  int elapsed =
      (*(int *)(scene + 0x461a4)) == 0
          ? frame + 660
          : frame + 660 - target_021ed34c[(*(int *)(scene + 0x461a4)) - 1];
  switch ((*(int *)(scene + 0x461a4))) {
  case 4:
    UpdateStageLayerBlendAndVisibility(scene, scene + 0x44c88, elapsed);
    break;
  case 5:
    SetLayerBlendAlpha(scene, 16 - elapsed / 2);
    break;
  case 6:
    LoadPhaseMeterTiles(scene, elapsed);
    break;
  }
  return frame + 660 > 900;
}
