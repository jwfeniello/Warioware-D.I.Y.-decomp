/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsColor ov017_021e78b4_usa_SelectGraphicsEditorTool
#define gGraphicsEditColor target_021a2b78
#define gGraphicsEditTarget target_021a2c94
#define SelectGraphicsColor_data_02200d3c target_02200d3c
#define gGraphicsColorPage target_021a2bb4
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define DrawPatternToolIcon target_021efc38
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaceColorMark target_021f35e0
#define PlaySoundEffect target_02005ba4
#define MoveGraphicsToolHighlight target_021e7b9c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern short gGraphicsEditColor;     /* the drawing colour */
extern short SelectGraphicsColor_data_02200d3c[];   /* press sound per colour, every 32nd entry */
extern unsigned gGraphicsColorPage;  /* optionPage when the colour was chosen */
extern int gGraphicsEditTarget;       /* enum GraphicsEditTarget */
void ApplyGraphicsSelection(GraphicsEditor *), FinishGraphicsToolStep_021f4ea4(GraphicsEditor *),
    DrawPatternToolIcon(GraphicsEditor *, int), SetEntryAnimation(GraphicsWidget *, int, int),
    SetSpriteAnimationIndex(u8 *, int), PlaceColorMark(GraphicsEditor *),
    PlaySoundEffect(GraphicsSound *, int), MoveGraphicsToolHighlight(GraphicsEditor *, GraphicsButton *);
}

/* Press handler of the colour buttons: finishes the running step, stores
 * the chosen colour and the option page, rebuilds the tool image for the
 * main engine sprites, and sets main button 5: inactive on the plain pages
 * (below images2524[0].heightTiles / 2 minus 1 on a record slot, minus 2
 * otherwise), else animation 0 with icon 95, active outside a piece edit.
 * Then moves the tool cursor, plays the colour's sound and moves the
 * highlight onto the colour button. */
extern "C" void SelectGraphicsColor(GraphicsEditor *editor) {
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  editor->toolStep = 0;
  gGraphicsEditColor = editor->colorGroup.selected;
  gGraphicsColorPage = editor->optionPage;
  DrawPatternToolIcon(editor, 24);
  int margin = (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART) ? 1 : 2;
  if ((unsigned)editor->optionPage <
      ((unsigned)editor->images2524[0].heightTiles >> 1) - margin) {
    editor->buttons[5].active = 0;
  } else {
    SetEntryAnimation(&editor->buttons[5], 0, 0);
    SetSpriteAnimationIndex(editor->buttons[5].image, 95);
    editor->buttons[5].active = !editor->subEdit;
  }
  PlaceColorMark(editor);
  PlaySoundEffect(&editor->soundEffects, SelectGraphicsColor_data_02200d3c[gGraphicsEditColor * 32]);
  MoveGraphicsToolHighlight(editor, &editor->colorButtons[editor->colorGroup.selected]);
}
