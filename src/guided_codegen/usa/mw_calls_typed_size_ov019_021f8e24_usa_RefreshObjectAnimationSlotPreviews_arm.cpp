/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationSlotPreviews ov019_021f8e24_usa_RefreshObjectAnimationSlotPreviews
#define SetFlagAndRefresh_0200d480 target_0200d480
#define gSaveWriteRecord target_021cb850
#define HasObjectAnimationFrames target_0203099c
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define SetObjectAnimationPreviewParams target_02032f98
#define MoveControlToControl target_0200ef78
#define SetControlVisibility target_0200ea20
#define DrawAnimationSlotObjectName target_021f1740
#define DrawObjectAnimationName target_021f1790
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawObjectSlotPreview target_021f1960
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* gSaveWriteRecord is CurrentGame; data_021cad24 + 0xB2C is the same word. */
extern u8 *gSaveWriteRecord, gSaveManagerHigh[];
int HasObjectAnimationFrames(u8 *game, int object, int art);
void SetObjectAnimationPreviewParams(EditorSprite *, u8 *game, int object, int art, int),
    SetFlagAndRefresh_0200d480(void *animation),
    MoveControlToControl(EditorControl *, EditorControl *), SetControlVisibility(EditorControl *, int),
    DrawAnimationSlotObjectName(MicrogameEditor *), DrawObjectAnimationName(MicrogameEditor *, int, int),
    SetEntryAnimation(EditorControl *, int, int), ConstructImageBuffer(int *),
    InitCanvasSurface(int *, int, int), FillCanvas(int *, int),
    DrawObjectSlotPreview(MicrogameEditor *, int *, int, int, EditorControl *), DestructImageBuffer(int *);
}
/* The game being edited, addressed from 021cad24 in the second loop. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define ARTS_PER_OBJECT 4
/* objectInfoControls[ART_ENTRIES + art] are the art entries, [ART_MARKER]
 * marks the art shown and [FADE_BAR] is the fade bar. */
#define ART_ENTRIES 5
#define ART_MARKER 9
#define FADE_BAR 10

/* Shows the arts of the object picked for an argument (chosenObject): sets
 * the art preview to its first art with frames (speedOverride -1, playback
 * 1, elapsed 0, not started), restarts the animations of
 * objectInfoControls[1], [2] and the fade bar, puts the art marker on the
 * shown art's entry, hides the fade bar, draws the object and art names,
 * and draws the 16 x 16 icon of each art with frames on its entry (the
 * other entries get animation 0). */
extern "C" void RefreshObjectAnimationSlotPreviews(MicrogameEditor *editor) {
  for (int i = 0; i < ARTS_PER_OBJECT; ++i) {
    u8 **save = &gSaveWriteRecord;
    if (HasObjectAnimationFrames(*save, editor->chosenObject, i)) {
      SetObjectAnimationPreviewParams(&editor->artPreview, *save, editor->chosenObject, i, 0);
      editor->artPreview.speedOverride = -1;
      editor->artPreview.playback = 1;
      editor->artPreview.elapsed = 0;
      editor->artPreview.started = 0;
      break;
    }
  }
  SetFlagAndRefresh_0200d480(editor->objectInfoControls[1].animation);
  SetFlagAndRefresh_0200d480(editor->objectInfoControls[2].animation);
  MoveControlToControl(
      &editor->objectInfoControls[ART_MARKER],
      &editor->objectInfoControls[ART_ENTRIES + (unsigned)editor->artPreview.art]);
  SetFlagAndRefresh_0200d480(editor->objectInfoControls[FADE_BAR].animation);
  SetControlVisibility(&editor->objectInfoControls[FADE_BAR], 0);
  DrawAnimationSlotObjectName(editor);
  DrawObjectAnimationName(editor, editor->chosenObject, editor->artPreview.art);
  for (int i = 0; i < ARTS_PER_OBJECT; ++i) {
    EditorControl *entry = &editor->objectInfoControls[i + ART_ENTRIES];
    SetEntryAnimation(entry, 0, 0);
    if (HasObjectAnimationFrames(EDITED_GAME, editor->chosenObject, i)) {
      SetEntryAnimation(entry, 1, 0);
      int image[10];   /* a CanvasSurface (0x28 bytes) */
      ConstructImageBuffer(image);
      InitCanvasSurface(image, 4, 4);
      FillCanvas(image, 0);
      DrawObjectSlotPreview(editor, image, editor->chosenObject, i, entry);
      DestructImageBuffer(image);
    }
  }
}
