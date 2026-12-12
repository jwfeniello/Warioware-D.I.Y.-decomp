/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillGraphicsEditorLayer ov017_021e9b2c_usa_FillGraphicsEditorLayer
#define FillBufferRange target_01ff8398
#define PlayGraphicsEditorChangeSound target_021f3434
#define GetGraphicsToolPaletteOffset target_021f5de8
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define NNS_SndHeapLoadState target_0208dd2c
#define IsIdle target_0208dea0
#define ActivateButtonAndPlaySound target_02037bd4
#define CheckGraphicsToolRestriction target_021f5f7c
#define AnimatePromptTextFromTable target_02037cf8
#define ApplyGraphicsSelection target_021f1dd4
#define SaveCanvasUndoSnapshot target_021f1a80
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern int target_021a2c88;
void FillBufferRange(u8 *, int), PlayGraphicsEditorChangeSound(u8 *);
int GetGraphicsToolPaletteOffset(u8 *);
}

extern "C" void FillGraphicsEditorLayer(u8 *scene,
                                                           u8 *button) {
  if (!FinishGraphicsToolStep_021f4ea4(scene)) {
    u8 *audio = (u8 *)&target_0219f040;
    NNS_SndHeapLoadState(*(u8 **)audio, 2);
    IsIdle(6, *(u8 **)audio);
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    if (!CheckGraphicsToolRestriction(scene)) {
      AnimatePromptTextFromTable(scene, button, 0, 0);
      ApplyGraphicsSelection(scene);
      FinishGraphicsToolStep_021f4ea4(scene);
      *(int *)(scene + 0x1cd94) = 0;
      SaveCanvasUndoSnapshot(scene);
      FillBufferRange(scene + 0x1ce40 + target_021a2c88 * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      GetGraphicsToolPaletteOffset(scene));
      PlayGraphicsEditorChangeSound(scene);
    }
  }
}
