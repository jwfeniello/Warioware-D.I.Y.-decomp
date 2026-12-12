/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsFontSet ov017_021ed660_usa_SelectGraphicsEditorHint
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define gRandom target_01ffe200
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define SetWidgetTextFromTable target_02037c78
#define LoadGraphicsEditorResourceSet target_021e48c8
#define BuildTextToolImage target_021f0d50
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define NNS_G2dMapScrToCharText target_0208b14c
#define ResetAnimationTimer_0200d4b4 target_0200d4b4
#define G2_GetBG1CharPtr target_02091228
#define GetMessageString target_0200c3cc
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* VRAM target of both engines' sprites (GRAPHICS_MAIN_ENGINE |
 * GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ), passed to the tool image builders. */
#define BOTH_ENGINES_OBJ 0x38
/* Entry 127 of the callback table: DrawGraphicsEditorHintText. */
#define CALLBACK_DRAW_HINT 127
/* Hint messages: HINT_MESSAGE + 0-9, picked at random. */
#define HINT_MESSAGE 0xe0008

/* The character canvas NNS_G2dCharCanvasInitForBG sets up (as CharCanvas in
 * prompt_char_canvas.h); methods[1] clears it to a colour. */
struct HintCanvasMethods {
  void (*method[4])(HintCanvasMethods *, int);
};
struct HintCanvas {
  int fields[5];
  HintCanvasMethods *methods;
};
extern "C" {
extern u8 gBgLayers[], gMessageBank[], gRandom[]; /* gRandom: random state */
extern MemberCallbackRecord target_02202600[], gNoCallback; /* the callback table, the empty callback */
void PlaySoundEffect(GraphicsSound *, int), SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int),
    LoadGraphicsEditorResourceSet(GraphicsEditor *), BuildTextToolImage(GraphicsEditor *, int),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidget *, int, int, int, int),
    NNS_G2dMapScrToCharText(u8 *, int, int, int, int, int, int, int),
    NNS_G2dCharCanvasInitForBG(HintCanvas *, u8 *, int, int, int), ResetAnimationTimer_0200d4b4(unsigned char *),
    SetControlVisibility(GraphicsWidget *, int);
u8 *G2_GetBG1CharPtr();
const char *GetMessageString(u8 *, int);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}
/* The widget's vtable; slot 3 restarts it. */
struct Control {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void reset(int);
};

/* Press handler of the font set buttons (fontWidgets[0]-[5]): unless the
 * button's set is already chosen, plays its sound (not when no set was
 * chosen yet) and sound 101, stores its id in fontSet, loads that font set
 * and rebuilds the text tool image (021f0d50), slides the cursor onto the
 * button, clears the hint area on BG1 and starts a random hint message:
 * the hint text widget draws it one character per call
 * (DrawGraphicsEditorHintText as its callbackA4) and the hint icon is
 * hidden until it ends. */
extern "C" void SelectGraphicsFontSet(GraphicsEditor *editor, GraphicsWidget *button) {
  int old = editor->fontSet;
  if (old == button->id)
    return;
  if (old != -1)
    PlaySoundEffect(&editor->soundEffects, button->info->pressSound);
  PlaySoundEffect(&editor->soundEffects, 101);
  editor->fontSet = button->id;
  SetWidgetTextFromTable(editor, button, 0);
  LoadGraphicsEditorResourceSet(editor);
  BuildTextToolImage(editor, BOTH_ENGINES_OBJ);
  MoveWidgetToAbsolutePositionAlt(&editor->fontWidgets[FONT_CURSOR], button->x, button->y, 8, 4);
  NNS_G2dMapScrToCharText(*(u8 **)(gBgLayers + 24), 22, 2, 5, 9, 32, 768, 0);
  HintCanvas canvas;
  NNS_G2dCharCanvasInitForBG(&canvas, G2_GetBG1CharPtr() + 0x6000, 22, 2, 4);
  canvas.methods->method[1]((HintCanvasMethods *)&canvas, 14);
  editor->hintText = GetMessageString(
      gMessageBank, RandomRangeInclusive_01ff80b4(gRandom, 0, 9) + HINT_MESSAGE);
  editor->hintTextX = 0;
  ResetAnimationTimer_0200d4b4(editor->fontWidgets[FONT_HINT_TEXT].motion);
  MemberCallbackRecord cb = target_02202600[CALLBACK_DRAW_HINT];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_TEXT].callbackA4 = cb;
  editor->fontWidgets[FONT_HINT_TEXT].flags40 &= ~1;
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_TEXT], 1);
  Control *control = (Control *)&editor->fontWidgets[FONT_HINT_TEXT];
  editor->fontWidgets[FONT_HINT_TEXT].id = 0;
  control->reset(0);
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_ICON], 0);
  *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_ICON].updateCallback = gNoCallback;
}
