/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSceneSelectionExit ov024_021ed19c_usa_AdvanceSceneSelectionExit
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
#define InterpolateQuadratic target_0200c4e8
#define GetSceneActorPositionIndex target_021ef6ec
#define SetSceneActorPairPosition target_021ef748
#define SelectPrimaryResource target_021ef100
#define SetPrimarySceneVariant target_021ef200
#define SelectLowerBackgroundLayer target_021ef180
#define UpdateLowerBackgroundLayer target_021ef2e0
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define StartInterpolationReversed target_0200c558
#define LinearInterpolate target_0200c4b8
#define EnterEditorState40AndLoadGraphics target_021efc28
#define ParseTransferDatesInRange target_021efc30
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define SetScenePanelVisibility target_021ef674
#define PlaySoundEffect target_02005ba4
#define CubicInterpolate target_0200c51c
/* NAMES END */
struct Record {
  int value, pad[4];
};
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[];
extern short target_021ef900[], target_021ef908[];
extern int target_020c0b70;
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
extern Record EnterEditorState40AndLoadGraphics[], target_021efc2c[], ParseTransferDatesInRange[],
    target_021efc34[], target_021efc38[];
}

extern "C" void AdvanceSceneSelectionExit(u8 *scene,
                                                             int timer) {
  int position;
  int frame;

  int k;
  int j;

  frame = timer >> 0xC;
  if (frame > 0x41) {
    SetControlVisibility(scene + 0x44018, 0);
  } else if (frame > 0x28) {
    SetAnimationIfChanged(scene + 0x43280,
                    GetSceneActorPositionIndex(scene, (*(int *)(scene + 0x411F4)), 9));
    SetAnimationIfChanged(scene + 0x440E0, 0x3F);
    SetControlVisibility(scene + 0x44018, 1);
  }
  if ((frame >= 0x10) && (frame <= 0x28)) {
    k = 0;
    do {
      SetControlVisibility((void *)((k * 0x170) + (scene + 0x43328)), 1);
      k += 1;
    } while (k < 2);
    position = InterpolateQuadratic(frame, 0x10, 0x28, 0x1C8000, 0x7A000);
    (*(int *)(scene + 0x44754)) = position;
    SetSceneActorPairPosition(scene, ((*(int *)(scene + 0x44754)) >> 0xC));
  } else {
    j = 0;
    do {
      SetControlVisibility((void *)((j * 0x170) + (scene + 0x43328)), 0);
      j += 1;
    } while (j < 2);
  }
  {
    short y = (short)(((int)(*(int *)(scene + 0x44754)) >> 0xC) - 0x4A);
    *(short *)(scene + 0x4419C) = 0x80;
    *(short *)(scene + 0x4419E) = y;
  }
  if (frame > 0x41) {
    SetControlVisibility(scene + 0x44188, 0);
  } else if (frame > 0x28) {
    SetAnimationIfChanged(scene + 0x44250, 0xA);
  }
  if (frame >= 0x63) {
    (*(short *)(scene + 0x4447C)) =
        (short)InterpolateQuadratic(frame, 0x63, 0x69, 0x80, -0x80);
  } else if ((frame < 9) && (frame >= 1)) {
    (*(short *)(scene + 0x4447C)) = StartInterpolationReversed(frame, 1, 8, 0x180, 0x80);
    SetControlVisibility(scene + 0x44468, 1);
  }
  (*(int *)(scene + 0x44748)) = LinearInterpolate(
      frame, 0, 0xF0, (*(int *)(scene + 0x4474C)), (*(int *)(scene + 0x44750)));
  for (int i = 0; i < 14; ++i) {
    if (frame <= (int)EnterEditorState40AndLoadGraphics[i].value) {
      SelectPrimaryResource(scene, target_021efc2c[i].value);
      SetPrimarySceneVariant(scene, ParseTransferDatesInRange[i].value);
      SelectLowerBackgroundLayer(scene, target_021efc34[i].value);
      UpdateLowerBackgroundLayer(scene, target_021efc38[i].value);
      UpdateSceneScrollOffset_021ef5f8(scene, 1);
      return;
    }
  }
}
