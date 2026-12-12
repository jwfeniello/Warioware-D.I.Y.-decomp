/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpScenePositions ov024_021eca2c_usa_SetUpScenePositions
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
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
extern Display target_020c94f4;
extern int target_020c0b70;
extern short target_021ef908[], target_021ef900[];
int GetSceneActorPositionIndex(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    SetSceneActorPairPosition(u8 *, int), SetAnimationIfChanged(u8 *, int),
    SetScenePanelVisibility(u8 *, int);
}
extern "C" void SetUpScenePositions(u8 *scene) {
  SetSpriteAnimationIndex(scene + 0x43280,
                  GetSceneActorPositionIndex(scene, *(int *)(scene + 0x411f4) + 1, 0));
  *(int *)(scene + 0x432b4) = (target_020c0b70 << 12) / 120;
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
  target_020c94f4.a = 1;
  target_020c94f4.b = 1;
  target_020c94f4.c = 1;
  target_020c94f4.d = 1;
  scene[0x46307] = 0;
}
