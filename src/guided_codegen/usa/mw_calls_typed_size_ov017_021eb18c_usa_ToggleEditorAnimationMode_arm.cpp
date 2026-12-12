/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorAnimationMode ov017_021eb18c_usa_ToggleEditorAnimationMode
#define AnimatePromptTextFromTable target_02037cf8
#define GetObjectAnimationByte16 target_02031458
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define DrawSelectionFrame target_021f2d0c
#define UpdateGraphicsToolFrame target_021f388c
#define UpdateGraphicsMenuObjects target_021f3ae8
#define SetZoomLevelIcon target_021f3518
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2bcc, target_021a2c8c;
int GetObjectAnimationByte16(u8 *, int, int);
void AnimatePromptTextFromTable(u8 *, u8 *, int, int), PlaySoundEffect(u8 *, int),
    ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), ClampCanvasScrollAndUpdateArrows(u8 *),
    DrawSelectionFrame(u8 *), target_021f311c(u8 *), UpdateGraphicsToolFrame(u8 *, int),
    UpdateGraphicsMenuObjects(u8 *, int), SetZoomLevelIcon(u8 *),
    SetControlVisibility(u8 *, int);
}

extern "C" void ToggleEditorAnimationMode(u8 *scene,
                                                             u8 *button) {
  if (GetObjectAnimationByte16(*(u8 **)(target_021cad24 + 0xb2c), target_021a2bcc,
                      target_021a2c8c) <= 1) {
    AnimatePromptTextFromTable(scene, button, 2, 0);
    PlaySoundEffect(scene + 0x2b64, 3);
    return;
  }
  scene[0x1cda8] = !scene[0x1cda8];
  ActivateButtonAndPlaySound(scene, button, !scene[0x1cda8], 1, 0);
  AnimatePromptTextFromTable(scene, button, scene[0x1cda8], 0);
  *(int *)(scene + 0xef2c) = -32768;
  ClampCanvasScrollAndUpdateArrows(scene);
  DrawSelectionFrame(scene);
  target_021f311c(scene);
  UpdateGraphicsToolFrame(scene, 0);
  UpdateGraphicsMenuObjects(scene, 0);
  SetZoomLevelIcon(scene);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(scene + 0x10a58 + i * 368, 0);
}
