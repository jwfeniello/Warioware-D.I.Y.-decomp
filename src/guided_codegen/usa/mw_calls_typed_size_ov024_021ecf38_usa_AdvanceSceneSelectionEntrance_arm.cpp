/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSceneSelectionEntrance ov024_021ecf38_usa_AdvanceSceneSelectionEntrance
#define SetAnimationIfChanged target_0200aa6c
#define GetSceneActorPositionIndex target_021ef6ec
#define SetControlVisibility target_0200ea20
#define SetSceneActorPairPosition target_021ef748
#define PlaySoundEffect target_02005ba4
#define SelectPrimaryResource target_021ef100
#define SetPrimarySceneVariant target_021ef200
#define SelectLowerBackgroundLayer target_021ef180
#define UpdateLowerBackgroundLayer target_021ef2e0
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define CubicInterpolate target_0200c51c
#define StartInterpolationReversed target_0200c558
#define gScreens target_020c94f4
#define gPlayTempo target_020c0b70
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define SetScenePanelVisibility target_021ef674
#define InterpolateQuadratic target_0200c4e8
#define LinearInterpolate target_0200c4b8
/* NAMES END */
struct Record {
  int value, pad[4];
};
typedef unsigned char u8;
extern "C" {
extern u8 gScreens[];
extern short target_021ef900[], target_021ef908[];
extern int gPlayTempo;
int _s32_div_f(int, int), GetSceneActorPositionIndex(void *, int, int);
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int),
    SetScenePanelVisibility(void *, int), SetSceneActorPairPosition(void *, int);
}
extern "C" {
void SetAnimationIfChanged(void *, int), PlaySoundEffect(void *, int),
    SelectPrimaryResource(void *, int), SetPrimarySceneVariant(void *, int),
    SelectLowerBackgroundLayer(void *, int), UpdateLowerBackgroundLayer(void *, int),
    UpdateSceneScrollOffset_021ef5f8(void *, int);
int CubicInterpolate(int, int, int, int, int),
    InterpolateQuadratic(int, int, int, int, int),
    StartInterpolationReversed(int, int, int, int, int),
    LinearInterpolate(int, int, int, int, int);
}
extern "C" {
extern Record target_021ef958[], target_021ef95c[], target_021ef960[],
    target_021ef964[], target_021ef968[];
}

extern "C" void AdvanceSceneSelectionEntrance(u8 *scene,
                                                                 int timer) {
  int position;
  int frame;

  int k;
  int j;

  frame = timer >> 0xC;
  if (frame >= 0x2E) {
    SetAnimationIfChanged(scene + 0x43280,
                    GetSceneActorPositionIndex(scene, (*(int *)(scene + 0x411F4)) + 1, 7));
  } else if (frame >= 0x15) {
    SetAnimationIfChanged(scene + 0x43280,
                    GetSceneActorPositionIndex(scene, (*(int *)(scene + 0x411F4)) + 1, 2));
  } else if (frame >= 0x10) {
    SetAnimationIfChanged(scene + 0x43280,
                    GetSceneActorPositionIndex(scene, (*(int *)(scene + 0x411F4)) + 1, 1));
  }
  if ((*(int *)(scene + 0x411F4)) != 0) {
    if (frame >= 0x24) {
      k = 0;
      do {
        SetControlVisibility((void *)((k * 0x170) + (scene + 0x43328)), 1);
        k += 1;
      } while (k < 2);
      position = CubicInterpolate(frame, 0x24, 0x3C, 0x72000, 0x1E0000);
      (*(int *)(scene + 0x44754)) = position;
      SetSceneActorPairPosition(scene, ((*(int *)(scene + 0x44754)) >> 0xC));
      if ((*(u8 *)(scene + 0x46307)) == 0) {
        PlaySoundEffect(scene + 0x462fc, 300);
        (*(u8 *)(scene + 0x46307)) = 1U;
      }
    } else if (frame >= 0x15) {
      j = 0;
      do {
        SetControlVisibility((void *)((j * 0x170) + (scene + 0x43328)), 1);
        j += 1;
      } while (j < 2);
    }
  }
  if (frame >= 0x15) {
    SetAnimationIfChanged(scene + 0x43F70, 0x18);
    SetControlVisibility(scene + 0x43EA8, 1);
  }
  if (frame <= 0x28) {
    (*(int *)(scene + 0x44748)) =
        StartInterpolationReversed(frame, 0, 0x28, (*(int *)(scene + 0x4474C)),
                        (*(int *)(scene + 0x44750)));
  }
  for (int i = 0; i < 4; ++i) {
    if (frame <= (int)target_021ef958[i].value) {
      SelectPrimaryResource(scene, target_021ef95c[i].value);
      SetPrimarySceneVariant(scene, target_021ef960[i].value);
      SelectLowerBackgroundLayer(scene, target_021ef964[i].value);
      UpdateLowerBackgroundLayer(scene, target_021ef968[i].value);
      UpdateSceneScrollOffset_021ef5f8(scene, 1);
      return;
    }
  }
}
