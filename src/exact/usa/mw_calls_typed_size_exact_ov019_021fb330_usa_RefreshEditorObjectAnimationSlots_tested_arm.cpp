/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectAnimationSlots ov019_021fb330_usa_RefreshEditorObjectAnimationSlots
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define GetObjectArtFrameCount target_02031458
#define GetObjectSize target_02030fec
#define SetObjectAnimationPreviewParams target_02032f98
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (the same word as
 * CurrentGame, 021cb850); the relocation names 021cad24. */
struct EditorGlobals {
  u8 prefix[0xb2c];
  u8 *game;
};
extern EditorGlobals gSaveManagerHigh;
/* Probably the number of frames of an art (byte 0x16 of its entry). */
int GetObjectArtFrameCount(u8 *game, int object, int art);
/* The object's size n: its art is (n + 1) * 16 pixels square. */
u8 GetObjectSize(u8 *game, int object);
void SetObjectAnimationPreviewParams(EditorSprite *, u8 *game, int object, int art, int),
    SetControlVisibility(void *, int), SetEntryAnimation(EditorControl *, int, int),
    MoveControlToControl(EditorControl *, EditorControl *);
}

#define ARTS_PER_OBJECT 4
#define FRAMES_PER_ART 4
/* artButtons: [art * 4 + frame] the frame buttons, [ART_BUTTONS + art] the
 * art buttons, [EMPTY_ART_MARKERS + art] the empty-art markers and
 * [ART_CURSOR] the art cursor. */
#define ART_BUTTONS 20
#define EMPTY_ART_MARKERS 24
#define ART_CURSOR 32
#define FRAME_UNUSED_ANIMATION 4

/* Refreshes the art panel for the selected object. When chosenArt is -1
 * it becomes the first art with frames. Shows that art on artPreview
 * (playback 2); for each art with frames shows its preview in
 * artSlotPreviews and hides its empty marker, otherwise shows the marker
 * and hides the preview. Gives each art button and marker the animation
 * of the object's size (GetObjectSize), each frame button
 * animation 0 when the art has that frame and 4 when not, and moves the
 * art cursor onto chosenArt's button. */
extern "C" void RefreshEditorObjectAnimationSlots(MicrogameEditor *editor) {
  int objectSize;
  int art;
  int frames;
  int frame;
  if (editor->chosenArt == -1) {
    for (int i = 0; i < ARTS_PER_OBJECT; ++i) {
      if (GetObjectArtFrameCount(gSaveManagerHigh.game, editor->object, i)) {
        editor->chosenArt = i;
        break;
      }
    }
  }
  u8 **game = &gSaveManagerHigh.game;
  SetObjectAnimationPreviewParams(&editor->artPreview, (*game), editor->object, editor->chosenArt, 0);
  editor->artPreview.playback = 2;
  objectSize = GetObjectSize((*game), editor->object);
  for (art = 0; art < ARTS_PER_OBJECT; ++art) {
    frames = GetObjectArtFrameCount((*game), editor->object, art);
    if (frames) {
      SetControlVisibility(&editor->artSlotPreviews[art], 1);
      SetObjectAnimationPreviewParams(&editor->artSlotPreviews[art], (*game), editor->object, art, 0);
      SetEntryAnimation(&editor->artButtons[art + ART_BUTTONS], 0, objectSize);
      SetControlVisibility(&editor->artButtons[art + EMPTY_ART_MARKERS], 0);
    } else {
      SetEntryAnimation(&editor->artButtons[art + EMPTY_ART_MARKERS], 0, objectSize);
      SetControlVisibility(&editor->artButtons[art + EMPTY_ART_MARKERS], 1);
      SetControlVisibility(&editor->artSlotPreviews[art], 0);
    }
    for (frame = 0; frame < FRAMES_PER_ART; ++frame)
      SetEntryAnimation(&editor->artButtons[frame + art * FRAMES_PER_ART], 0,
                        frame < frames ? 0 : FRAME_UNUSED_ANIMATION);
    SetEntryAnimation(&editor->artButtons[art + ART_BUTTONS], 0, objectSize);
  }
  MoveControlToControl(&editor->artButtons[ART_CURSOR], &editor->artButtons[editor->chosenArt + ART_BUTTONS]);
}
