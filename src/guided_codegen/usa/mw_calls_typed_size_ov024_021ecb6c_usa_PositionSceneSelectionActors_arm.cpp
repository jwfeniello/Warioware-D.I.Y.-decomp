/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSceneSelectionActors ov024_021ecb6c_usa_PositionSceneSelectionActors
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gScreens target_020c94f4
#define gPlayTempo target_020c0b70
#define _s32_div_f target_020b3f68
#define GetSceneActorPositionIndex target_021ef6ec
#define SetScenePanelVisibility target_021ef674
#define SetSceneActorPairPosition target_021ef748
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gScreens[];
extern short target_021ef900[], target_021ef908[];
extern int gPlayTempo;
int _s32_div_f(int, int), GetSceneActorPositionIndex(void *, int, int);
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int),
    SetScenePanelVisibility(void *, int), SetSceneActorPairPosition(void *, int);
}

extern "C" void PositionSceneSelectionActors(u8 *scene) {
  int position;
  int selection;
  int i;

  SetSpriteAnimationIndex(scene + 0x43280,
                  GetSceneActorPositionIndex(scene, (*(int *)(scene + 0x411F4)), 0));
  (*(int *)(scene + 0x432B4)) = _s32_div_f(gPlayTempo << 0xC, 0x78);
  SetControlVisibility(scene + 0x431B8, 1);
  position = (*(int *)(scene + 0x44748));
  (*(int *)(scene + 0x4474C)) = position;
  (*(int *)(scene + 0x44750)) = (int)(position + 0x2AA000);
  SetScenePanelVisibility(scene, 1);
  i = 0;
  do {
    SetControlVisibility((void *)((i * 0x170) + (scene + 0x438E8)), 1);
    i += 1;
  } while (i < 4);
  SetSpriteAnimationIndex(scene + 0x44530, 0xD);
  (*(short *)(scene + 0x4447C)) = 0x180;
  (*(short *)(scene + 0x4447E)) = 0x60;
  SetControlVisibility(scene + 0x44468, 0);
  SetSpriteAnimationIndex(scene + 0x440E0, 0);
  (*(short *)(scene + 0x4402C)) = 0x80;
  (*(short *)(scene + 0x4402E)) = 0x6E;
  SetControlVisibility(scene + 0x44018, 0);
  selection = (*(int *)(scene + 0x411F4)) - 1;
  if (selection < 0) {
    selection = 0;
  }
  if (selection > 3) {
    selection = 3;
  }
  SetSpriteAnimationIndex(scene + 0x433F0, target_021ef908[selection]);
  SetSpriteAnimationIndex(scene + 0x43560, target_021ef900[selection]);
  SetControlVisibility(scene + 0x43328, 0);
  SetControlVisibility(scene + 0x43498, 0);
  (*(int *)(scene + 0x44754)) = 0x1C8000;
  SetSceneActorPairPosition(scene, (*(int *)(scene + 0x44754)) >> 12);
  {
    short y = (short)(((int)(*(int *)(scene + 0x44754)) >> 0xC) - 0xC0);
    *(short *)(scene + 0x4419C) = 0x80;
    *(short *)(scene + 0x4419E) = y;
  }
  SetSpriteAnimationIndex(scene + 0x44250, 0xB);
  SetControlVisibility(scene + 0x44188, 1);
  (*(int *)(gScreens + 0x68)) = 1;
  (*(int *)(gScreens + 0x6C)) = 1;
  (*(int *)(gScreens + 0x190)) = 1;
  (*(int *)(gScreens + 0x194)) = 1;
}
