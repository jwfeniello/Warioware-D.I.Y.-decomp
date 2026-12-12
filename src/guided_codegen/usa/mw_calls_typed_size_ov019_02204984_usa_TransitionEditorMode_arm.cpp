/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransitionEditorMode ov019_02204984_usa_TransitionEditorMode
#define PositionEditorPanel_0220421c target_0220421c
#define SetAllObjectsField target_02034460
#define StartEditorObjectMotionPreview target_021f908c
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadEditorCursorTilemap_021f7950 target_021f7950
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void SetAllObjectsField(u8 *, int), StartEditorObjectMotionPreview(u8 *), GetSpriteTileOffsetForEngine(u8 *),
    LoadEditorCursorTilemap_021f7950(u8 *, int);
}
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" {
void target_021f33e4(u8 *, int, int, int), target_021f1b0c(u8 *, int, int, int),
    PositionEditorPanel_0220421c(u8 *, MemberCallbackRecord);
}

extern "C" void TransitionEditorMode(u8 *s) {
  int mode = (*(int *)(s + 177968));
  if (!(mode != 64 && mode != 66 && mode != 67))
    target_021f33e4(s, 18, 21, 0);
  else
    target_021f1b0c(s, 18, 21, 0);
  MemberCallbackRecord p = target_0220b5e0[29];
  p.encodedThisAdjustment -= 112;
  PositionEditorPanel_0220421c(s, p);
}
