/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGraphicsEditorPalette ov017_021e7444_usa_OpenGraphicsEditorPalette
#define GetMessageString target_0200c3cc
#define SetGraphicsEditorPalette target_02039534
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define BuildRotatedStampImage target_021f0180
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define SelectNodeEntry target_02011cc8
#define LoadStampSheetAndRenderIcons target_021f2358
#define LoadTwoResources target_0200136c
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFile target_01ff863c
#define ResetEditorIdleTimer target_02039d3c
#define SetSpriteAnimationIndex target_0200aa2c
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define MoveGraphicsToolHighlight target_021e7b9c
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
struct Flag {
  u8 active : 1, rest : 7;
};
extern "C" {
extern short target_021a2b78, target_02200d3c[], target_02200a7c[];
extern unsigned target_021a2bb4;
extern int target_021a2c94;
void ApplyGraphicsSelection(u8 *), FinishGraphicsToolStep_021f4ea4(u8 *), target_021efc38(u8 *, int),
    BuildRotatedStampImage(u8 *, int), SetEntryAnimation(u8 *, int, int),
    SetSpriteAnimationIndex(u8 *, int), PositionGraphicsToolCursor_021f35e0(u8 *),
    PlaySoundEffect(u8 *, int), MoveGraphicsToolHighlight(u8 *, u8 *),
    PositionGraphicsToolCursor_021f3650(u8 *), PositionGraphicsToolCursor_021f36b8(u8 *), SetControlVisibility(u8 *, int);
}
extern "C" {
extern u8 target_021a2760[], target_022052c4[];
extern u8 *target_02202c6c[][5];
u8 *GetMessageString(u8 *, int);
void SetGraphicsEditorPalette(u8 *, u8 *), SelectNodeEntry(u8 *, int),
    LoadStampSheetAndRenderIcons(u8 *), LoadTwoResources(u8 *), ReleaseImageBuffer(u8 *),
    LoadCanvasCharFile(u8 *, u8 *, int, int), ResetEditorIdleTimer(u8 *);
}

extern "C" void OpenGraphicsEditorPalette(u8 *scene) {
  ApplyGraphicsSelection(scene);
  FinishGraphicsToolStep_021f4ea4(scene);
  *(int *)(scene + 0x1cd94) = 0;
  if (target_021a2c94 == 2 || target_021a2c94 == 5)
    SetGraphicsEditorPalette(
        scene,
        GetMessageString(target_021a2760, *(short *)(scene + 0x49ce) + 0xf0089));
  else
    SetGraphicsEditorPalette(
        scene,
        GetMessageString(target_021a2760, *(short *)(scene + 0x49ce) + 0xf0074));
  *(short *)(scene + 0x1de08) = 0;
  *(int *)(scene + 0x1de0c) = 0;
  *(int *)(scene + 0x1de10) = 0;
  SelectNodeEntry(scene + 0x7bfc, *(short *)(scene + 0x1de08));
  PositionGraphicsToolCursor_021f3650(scene);
  int active = 0;
  if (!scene[0x1cd9c]) {
    int special = target_021a2c94 == 2 || target_021a2c94 == 5;
    if (*(short *)(scene + 0x49ce) == 4 - (!special))
      active = 1;
  }
  if (active)
    SetEntryAnimation(scene + 0x9658, 0, 2);
  scene[0x9684] = (scene[0x9684] & ~1) | (active & 1);
  LoadStampSheetAndRenderIcons(scene);
  LoadTwoResources(target_022052c4);
  ReleaseImageBuffer(scene + 0x2614);
  int idx = *(short *)(scene + 0x49ce);
  int special = target_021a2c94 == 2 || target_021a2c94 == 5;
  LoadCanvasCharFile(scene + 0x2614, target_02202c6c[special][idx], 0, 1);
  BuildRotatedStampImage(scene, 56);
  PlaySoundEffect(scene + 0x2b64, 5);
  ResetEditorIdleTimer(scene);
}
