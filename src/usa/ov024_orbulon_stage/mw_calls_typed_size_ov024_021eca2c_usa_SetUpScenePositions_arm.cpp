/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnLost ov024_021eca2c_usa_SetUpScenePositions
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gPlayTempo target_020c0b70
#define GetSceneActorPositionIndex target_021ef6ec
#define SetSceneActorPairPosition target_021ef748
#define SetAnimationIfChanged target_0200aa6c
#define SetScenePanelVisibility target_021ef674
/* NAMES END */

typedef unsigned char u8;
struct Display {
  u8 pad[0x68];
  int a, b;
  u8 pad2[0x120];
  int c, d;
};
extern "C" {
extern Display gScreens;
extern int gPlayTempo;
extern short target_021ef908[], target_021ef900[];
int GetSceneActorPositionIndex(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    SetSceneActorPairPosition(u8 *, int), SetAnimationIfChanged(u8 *, int),
    SetScenePanelVisibility(u8 *, int);
}
extern "C" void OrbulonStage_OnLost(u8 *scene) {
  SetSpriteAnimationIndex(scene + 0x43280,
                  GetSceneActorPositionIndex(scene, *(int *)(scene + 0x411f4) + 1, 0));
  *(int *)(scene + 0x432b4) = (gPlayTempo << 12) / 120;
  SetControlVisibility(scene + 0x431b8, 1);
  *(int *)(scene + 0x4474c) = *(int *)(scene + 0x44748);
  *(int *)(scene + 0x44750) = *(int *)(scene + 0x4474c) + (170 << 12);
  *(int *)(scene + 0x44754) = 114 << 12;
  SetSceneActorPairPosition(scene, *(int *)(scene + 0x44754) >> 12);
  if (*(int *)(scene + 0x411f4)) {
    SetSpriteAnimationIndex(scene + 0x433f0,
                    target_021ef908[*(int *)(scene + 0x411f4)]);
    SetSpriteAnimationIndex(scene + 0x43560,
                    target_021ef900[*(int *)(scene + 0x411f4)]);
  }
  SetControlVisibility(scene + 0x43328, 0);
  SetControlVisibility(scene + 0x43498, 0);
  SetAnimationIfChanged(scene + 0x43f70, 0);
  SetScenePanelVisibility(scene, 1);
  gScreens.a = 1;
  gScreens.b = 1;
  gScreens.c = 1;
  gScreens.d = 1;
  scene[0x46307] = 0;
}
