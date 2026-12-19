/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollEditorObjectPreview ov019_021e9d6c_usa_ScrollEditorObjectPreview
#define gScreens target_020c94f4
#define SetTileLayer target_02016854
#define DrawEditorRegionPreviewBox target_022018bc
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define StartEditorObjectMotionPreview target_021f908c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gScreens[];  /* background layer settings */
void SetTileLayer(void *, void *, int, int), DrawEditorRegionPreviewBox(MicrogameEditor *),
    /* probably UpdateMicrogameObjectMotion (steers the object by its motion) */
    target_01ffc2e4(MicrogameRuntime *, int), ApplyMicrogameObjectVelocity(MicrogameRuntime *, int),
    SubmitMicrogameObjectPosition(MicrogameRuntime *, int object, int art, int frame),
    StartEditorObjectMotionPreview(MicrogameEditor *);
}
/* EditorSprite.flags as bit fields: bit 3 is CONTROL_VISIBLE. */
struct WidgetState {
  unsigned char pad : 3, active : 1, rest : 4;
};

/* Sub-screen background scroll words in the layer settings. */
#define SUB_LAYER_A_X (*(int *)(gScreens + 0x1DC))
#define SUB_LAYER_A_Y (*(int *)(gScreens + 0x1E0))
#define SUB_LAYER_B_X (*(int *)(gScreens + 0x1F4))
#define SUB_LAYER_B_Y (*(int *)(gScreens + 0x1F8))
/* A motion preview restarts after 60 ticks (20.12). */
#define MOTION_PREVIEW_TICKS 0x3c000

/* Runs while the panel showing the rule preview moves: scrolls two
 * sub-screen background layers with it (the second 24 pixels higher). In
 * the area states (9, 22, 45, 51: frame 55; 52: frame 39) redraws the area
 * box onto canvas2B8F8 through tileGraphics[2]. Then, except in state 22,
 * advances the motion preview of the selected object while its sprite in
 * ruleDisplay is shown and the area is not being moved: in states 9 and 45 it
 * restarts the preview once the sprite's time reaches 60 ticks; in 51 and
 * 52 it moves the object one step in the runtime and draws it with
 * previewArt. */
extern "C" void ScrollEditorObjectPreview(MicrogameEditor *editor,
                                          EditorPanel *panel) {
  SUB_LAYER_A_X = 0 - (panel->x + panel->originX);
  SUB_LAYER_A_Y = 0 - (panel->y + panel->originY);
  SUB_LAYER_B_X = 0 - (panel->x + panel->originX);
  SUB_LAYER_B_Y = -24 - (panel->y + panel->originY);
  switch (editor->state.current) {
  case EDITOR_START_AREA:
  case EDITOR_CONTACT_AREA:
  case EDITOR_JUMP_AREA:
  case EDITOR_ROAM_AREA:
    SetTileLayer(editor->tileGraphics[2], editor->canvas2B8F8, 55, 1);
    DrawEditorRegionPreviewBox(editor);
    break;
  case EDITOR_ROAM_SPEED:
    SetTileLayer(editor->tileGraphics[2], editor->canvas2B8F8, 39, 1);
    DrawEditorRegionPreviewBox(editor);
    break;
  }
  int state = editor->state.current;
  if (state == EDITOR_CONTACT_AREA)
    return;
  int object = editor->object;
  EditorSprite *sprite = &editor->ruleDisplay.sprites[object];
  if (!((WidgetState *)&sprite->flags)->active || editor->areaMoving)
    return;
  switch (state) {
  case EDITOR_JUMP_AREA:
  case EDITOR_START_AREA:
    if (sprite->time >= MOTION_PREVIEW_TICKS)
      StartEditorObjectMotionPreview(editor);
    break;
  case EDITOR_ROAM_AREA:
  case EDITOR_ROAM_SPEED:
    target_01ffc2e4(&editor->runtime, object);
    ApplyMicrogameObjectVelocity(&editor->runtime, editor->object);
    SubmitMicrogameObjectPosition(&editor->runtime, editor->object,
                                  editor->previewArt, 0);
    break;
  }
}
