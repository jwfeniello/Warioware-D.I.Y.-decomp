/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsPageItem ov017_021e79fc_usa_SelectGraphicsEditorPalette
#define SelectGraphicsPageItem_data_02200a7c target_02200a7c
#define gGraphicsEditTarget target_021a2c94
#define PlaySoundEffect target_02005ba4
#define MoveGraphicsToolHighlight target_021e7b9c
#define BuildRotatedStampImage target_021f0180
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaceStampMark target_021f3650
#define PlaceGlyphMark target_021f36b8
#define SetControlVisibility target_0200ea20
#define BuildTextToolImage target_021f0d50
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern short SelectGraphicsPageItem_data_02200a7c[];   /* press sound per page item, every 32nd entry */
extern int gGraphicsEditTarget;       /* enum GraphicsEditTarget */
void BuildRotatedStampImage(GraphicsEditor *, int),
    SetSpriteAnimationIndex(u8 *, int), PlaySoundEffect(GraphicsSound *, int),
    MoveGraphicsToolHighlight(GraphicsEditor *, GraphicsButton *),
    PlaceStampMark(GraphicsEditor *), PlaceGlyphMark(GraphicsEditor *),
    SetControlVisibility(GraphicsWidget *, int);
}
extern "C" void BuildTextToolImage(GraphicsEditor *, int); /* text tool image builder */

/* Press handler of the page item buttons. For the stamp tool: the chosen
 * item and the shown page become the chosen stamp, the stamp image is
 * rebuilt for the main engine sprites, main button 5 is active with icon
 * 97 only for the last stamp category outside a piece edit, and widget 6
 * of toolPanel is hidden. For the text tool: the item and page become
 * the chosen glyph and the text image is rebuilt. Both move the tool
 * cursor, play the item's sound and move the highlight onto the item. */
extern "C" void SelectGraphicsPageItem(GraphicsEditor *editor) {
  switch (editor->toolGroup.selected) {
  case GRAPHICS_TOOL_STAMP: {
    editor->stampItem = editor->pageItemGroup.selected;
    editor->stampItemPage = editor->stampPage;
    BuildRotatedStampImage(editor, 24);
    int lastCategory = 0;
    if (!editor->subEdit) {
      int recordSlot = gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART;
      if (editor->stampCategoryGroup.selected == 4 - (!recordSlot))
        lastCategory = 1;
    }
    if (lastCategory)
      SetSpriteAnimationIndex(editor->buttons[5].image, 97);
    GRAPHICS_SET_ACTIVE(&editor->buttons[5], lastCategory);
    PlaceStampMark(editor);
    PlaySoundEffect(&editor->soundEffects,
                    SelectGraphicsPageItem_data_02200a7c[editor->stampItem * 32]);
    MoveGraphicsToolHighlight(editor, &editor->pageItemButtons[editor->pageItemGroup.selected]);
    SetControlVisibility(&editor->toolPanel[6], 0);
    break;
  }
  case GRAPHICS_TOOL_TEXT:
    editor->textItem = editor->pageItemGroup.selected;
    editor->textItemPage = editor->textPage;
    BuildTextToolImage(editor, 24);
    PlaceGlyphMark(editor);
    PlaySoundEffect(&editor->soundEffects,
                    SelectGraphicsPageItem_data_02200a7c[editor->textItem * 32]);
    MoveGraphicsToolHighlight(editor, &editor->pageItemButtons[editor->pageItemGroup.selected]);
    break;
  }
}
