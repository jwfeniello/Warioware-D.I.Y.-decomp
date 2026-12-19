/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadObjectViewCornerIcon ov019_021f72fc_usa_call
#define LoadRuleCornerIcon ov019_021f7370_usa_call
#define LoadWinConditionsCornerIcon ov019_021f7734_usa_call
#define LoadWinGroupCornerIcon ov019_021f77a8_usa_call
#define ShowEditorQuestionButtons ov019_021fc9c0_usa_call
#define RemoveEditorDrawnArea ov019_02201864_usa_call
#define SetEditorBgMode1 ov019_022043bc_usa_call
#define SetEditorBgMode2 ov019_02204418_usa_call
#define SetMotionReverse target_0200ee2c
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define GetSpriteTileNumber target_0200aa84
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define UpdateRegionPopupButtons target_021fc8a0
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/microgame_editor.h"
#include "wwdiy/scene.h"

extern "C" {
int GetSpriteTileNumber(void *image);
void QueueCanvasToVramDmaCopy(CanvasSurface *canvas, int vramTarget, int source, int destination, int size);
void JumpObjectMotionToForwardEnd(EditorControl *);
void SetMotionReverse(EditorControl *, int);
void UpdateRegionPopupButtons(MicrogameEditor *editor);
void SetControlVisibility(void *, int);
void PlaySoundEffect(void *, int);
}

/* The sprite tiles of both engines, as QueueCanvasToVramDmaCopy takes
 * them; a tile number counts 128 bytes. */
#define MAIN_SPRITE_TILES (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define SUB_SPRITE_TILES (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
#define TILE_SHIFT 7
/* Icons of images[2]. */
#define ICON_RULE 1       /* + rule: Start, AI 1-5 */
#define ICON_WIN 29
#define ICON_WIN_GROUP 30 /* + group */

/* These four put an icon into the sprite at the corner of the screen,
 * controlsEDB0[3]: the object view's icon and the win conditions' icon on
 * both screens, and the icon of the open AI or win condition group on the
 * sub screen only. */
extern "C" void LoadObjectViewCornerIcon(MicrogameEditor *editor) {
  QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), MAIN_SPRITE_TILES, 0,
                           GetSpriteTileNumber(editor->controlsEDB0[3].image) << TILE_SHIFT, EDITOR_ICON_BYTES);
  QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), SUB_SPRITE_TILES, 0,
                           GetSpriteTileNumber(editor->controlsEDB0[3].image) << TILE_SHIFT, EDITOR_ICON_BYTES);
}

extern "C" void LoadRuleCornerIcon(MicrogameEditor *editor) {
  QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), SUB_SPRITE_TILES, EDITOR_ICON_BYTES * (editor->rule + ICON_RULE),
                           GetSpriteTileNumber(editor->controlsEDB0[3].image) << TILE_SHIFT, EDITOR_ICON_BYTES);
}

extern "C" void LoadWinConditionsCornerIcon(MicrogameEditor *editor) {
  QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), MAIN_SPRITE_TILES, EDITOR_ICON_BYTES * ICON_WIN,
                           GetSpriteTileNumber(editor->controlsEDB0[3].image) << TILE_SHIFT, EDITOR_ICON_BYTES);
  QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), SUB_SPRITE_TILES, EDITOR_ICON_BYTES * ICON_WIN,
                           GetSpriteTileNumber(editor->controlsEDB0[3].image) << TILE_SHIFT, EDITOR_ICON_BYTES);
}

extern "C" void LoadWinGroupCornerIcon(MicrogameEditor *editor) {
  QueueCanvasToVramDmaCopy(EDITOR_IMAGE(editor, 2), SUB_SPRITE_TILES, EDITOR_ICON_BYTES * (editor->rule + ICON_WIN_GROUP),
                           GetSpriteTileNumber(editor->controlsEDB0[3].image) << TILE_SHIFT, EDITOR_ICON_BYTES);
}

/* The buttons for a question of a set-up wizard: shows Next, Back and the
 * view's Back, and sends every other toolbar button away. */
extern "C" void ShowEditorQuestionButtons(MicrogameEditor *editor) {
  JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_EDIT]);
  JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_VIEW]);
  JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_ADD]);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_RULES_BACK], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_VIEW_BACK], 1);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_NEXT], 1);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_NEXT_TOP], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_BACK], 1);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_BACK_TOP], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_CANCEL], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_CANCEL_TOP], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_DELETE], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_MOVE_UP], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_MOVE_DOWN], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_COPY], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_CONFIRM_OK], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_CONFIRM_BACK], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_CONFIRM_WIDE], 0);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_SETUP_EXIT], 0);
}

/* Removes the area drawn on the stage: hides the object shown inside it,
 * except when the area is only looked at for a contact, and plays the
 * cancel sound. */
extern "C" void RemoveEditorDrawnArea(MicrogameEditor *editor) {
  editor->motionPreview = 0;
  UpdateRegionPopupButtons(editor);
  if (editor->state.current != EDITOR_CONTACT_AREA)
    SetControlVisibility(&editor->ruleDisplay.sprites[editor->object], 0);
  PlaySoundEffect(editor->soundEffects, 6);
}

/* Sets up the main screen's backgrounds for the editor's pages: all four
 * unscrolled apart from BG1 and BG2, and BG2 and BG3 as text layers (1,
 * the question pages) or as affine ones (2, the object view), which is
 * probably what the two fields choose. */
extern "C" void SetEditorBgMode1(void) {
  volatile ScreenSettings *screen = &gScreens[SCREEN_MAIN];
  screen->bgScroll[0][0] = 0;
  screen->bgScroll[0][1] = 0;
  screen->bgScroll[3][0] = 0;
  screen->bgScroll[3][1] = 0;
  screen->unknown14 = 1;
  *(volatile int *)screen->pad4C = 1;
}

extern "C" void SetEditorBgMode2(void) {
  volatile ScreenSettings *screen = &gScreens[SCREEN_MAIN];
  screen->bgScroll[0][0] = 0;
  screen->bgScroll[0][1] = 0;
  screen->bgScroll[3][0] = 0;
  screen->bgScroll[3][1] = 0;
  screen->unknown14 = 2;
  *(volatile int *)screen->pad4C = 2;
}
