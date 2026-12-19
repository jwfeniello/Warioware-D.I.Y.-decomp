/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsStampCategory ov017_021e7444_usa_OpenGraphicsEditorPalette
#define gGraphicsEditTarget target_021a2c94
#define SetDefaultMessageBarText target_02039534
#define gMessageBank target_021a2760
#define str_Menu_GTG_ov017 target_022052c4
#define SetRomDirectory target_0200136c
#define GetMessageString target_0200c3cc
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define BuildRotatedStampImage target_021f0180
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define SelectRadioButton target_02011cc8
#define LoadStampSheetAndRenderIcons target_021f2358
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFile target_01ff863c
#define ResetEditorIdleTimer target_02039d3c
#define PlaceStampMark target_021f3650
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsEditTarget;       /* enum GraphicsEditTarget */
void ApplyGraphicsSelection(GraphicsEditor *), FinishGraphicsToolStep_021f4ea4(GraphicsEditor *),
    BuildRotatedStampImage(GraphicsEditor *, int), SetEntryAnimation(GraphicsWidget *, int, int),
    PlaySoundEffect(GraphicsSound *, int);
}
extern "C" {
extern u8 gMessageBank[], str_Menu_GTG_ov017[]; /* str_Menu_GTG_ov017: passed to SetRomDirectory */
extern u8 *target_02202c6c[][5];  /* stamp sheet file per category; row 1 for record slots */
u8 *GetMessageString(u8 *, int);
void SetDefaultMessageBarText(GraphicsEditor *, u8 *), SelectRadioButton(GraphicsButtonGroup *, int),
    LoadStampSheetAndRenderIcons(GraphicsEditor *), SetRomDirectory(u8 *), ReleaseImageBuffer(GraphicsSurface *),
    LoadCanvasCharFile(GraphicsSurface *, u8 *, int, int), ResetEditorIdleTimer(GraphicsEditor *);
void PlaceStampMark(GraphicsEditor *);
}

/* Press handler of the stamp category buttons: finishes the running step,
 * passes the category's message (0xF0089 + category on a record slot,
 * 0xF0074 + category otherwise) to SetDefaultMessageBarText, resets the
 * chosen stamp and the stamp page to 0, and moves the tool cursor. Main
 * button 5 is active (animation 2) only for the last category outside a
 * piece edit. Then loads the category's stamp sheet into stampSheet and
 * rebuilds the stamp image for both engines' sprites. */
extern "C" void SelectGraphicsStampCategory(GraphicsEditor *editor) {
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  editor->toolStep = 0;
  if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART)
    SetDefaultMessageBarText(
        editor,
        GetMessageString(gMessageBank, editor->stampCategoryGroup.selected + 0xf0089));
  else
    SetDefaultMessageBarText(
        editor,
        GetMessageString(gMessageBank, editor->stampCategoryGroup.selected + 0xf0074));
  editor->stampItem = 0;
  editor->stampItemPage = 0;
  editor->stampPage = 0;
  SelectRadioButton(&editor->pageItemGroup, editor->stampItem);
  PlaceStampMark(editor);
  int lastCategory = 0;
  if (!editor->subEdit) {
    int recordSlot = gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART;
    if (editor->stampCategoryGroup.selected == 4 - (!recordSlot))
      lastCategory = 1;
  }
  if (lastCategory)
    SetEntryAnimation(&editor->buttons[5], 0, 2);
  GRAPHICS_SET_ACTIVE(&editor->buttons[5], lastCategory);
  LoadStampSheetAndRenderIcons(editor);
  SetRomDirectory(str_Menu_GTG_ov017);
  ReleaseImageBuffer(&editor->stampSheet);
  int category = editor->stampCategoryGroup.selected;
  int recordSlot = gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART;
  LoadCanvasCharFile(&editor->stampSheet, target_02202c6c[recordSlot][category], 0, 1);
  BuildRotatedStampImage(editor, 56);
  PlaySoundEffect(&editor->soundEffects, 5);
  ResetEditorIdleTimer(editor);
}
