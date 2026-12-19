/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateGameOver ov024_021ee408_usa_UpdateSceneSpritePositions
#define CubicInterpolate target_0200c51c
#define SetControlVisibility target_0200ea20
#define SetSceneActorPairPosition target_021ef748
#define StartInterpolationReversed target_0200c558
#define SelectPrimaryResource target_021ef100
#define SetPrimarySceneVariant target_021ef200
#define SelectLowerBackgroundLayer target_021ef180
#define UpdateLowerBackgroundLayer target_021ef2e0
/* NAMES END */

typedef unsigned char u8;
extern "C" {
int CubicInterpolate(int, int, int, int, int),
    StartInterpolationReversed(int, int, int, int, int);
void SetControlVisibility(u8 *, int), SetSceneActorPairPosition(u8 *, int),
    SelectPrimaryResource(u8 *, int), SetPrimarySceneVariant(u8 *, int),
    SelectLowerBackgroundLayer(u8 *, int), UpdateLowerBackgroundLayer(u8 *, int);
}
extern "C" void OrbulonStage_UpdateGameOver(u8 *scene,
                                                              int time) {
  int frame = time >> 12;
  if (frame > 200)
    *(short *)(scene + 0x4447e) = CubicInterpolate(frame, 200, 230, 96, 288);
  else if (frame >= 90 && frame <= 120) {
    *(short *)(scene + 0x4447e) = StartInterpolationReversed(frame, 90, 120, 288, 96);
    SetControlVisibility(scene + 0x44468, 1);
  }
  if (frame > 35) {
    *(int *)(scene + 0x44754) =
        CubicInterpolate(frame, 36, 60, 110 << 12, 480 << 12);
    SetSceneActorPairPosition(scene, *(int *)(scene + 0x44754) >> 12);
    if (*(int *)(scene + 0x44754) > (480 << 12))
      for (int i = 0; i < 2; i++)
        SetControlVisibility(scene + 0x43328 + i * 0x170, 0);
  } else if (frame > 10) {
    *(int *)(scene + 0x44754) = 110 << 12;
    SetSceneActorPairPosition(scene, *(int *)(scene + 0x44754) >> 12);
  }
  SelectPrimaryResource(scene, -1);
  SetPrimarySceneVariant(scene, 0);
  SelectLowerBackgroundLayer(scene, -1);
  UpdateLowerBackgroundLayer(scene, 0);
}
