/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMessageBarText main_0203724c_usa_DrawPromptMessage
#define NNSi_G2dGetTextDirection target_02037360
#define MeasureMessageGlyph target_0200b7d4
#define CopyCanvasToVram target_01ff8724
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
// NNS_G2dTextCanvasInit: (text canvas, character canvas, font, spacing x, y).
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
// The tag callback of the tagged text drawing (NNSiG2dTagCallback).
extern u8 MeasureMessageGlyph[];
// (canvas, target, VRAM offset): copies a canvas surface to VRAM.
void CopyCanvasToVram(CanvasSurface *, int, int);
// NNS_G2dCharCanvasInitForBG: (canvas, characters, width, height, colour
// bits).
void target_0208b098(CharCanvas *, u8 *, int, int, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

#define TEXT_COLOR_BITS 4
#define BAR_TEXT_BACKGROUND 1
#define BAR_TEXT_COLOR 2

// SCENE_STEP_DRAW_BAR_TEXT, the callbackA4 of the message bar's widget:
// draws barText (tagged text, nothing when null) into barImages[1] on a
// cleared background, sends it to sub BG1 and sets the widget's
// callbackA4 to SCENE_STEP_REFRESH_TILES.
extern "C" void DrawMessageBarText(SceneBase *scene, SceneWidget *widget) {
  CharCanvas characters;
  TextCanvas canvas;
  target_0208b098(&characters, scene->barImages[1].pixels, BAR_COLUMNS, BAR_ROWS,
                      TEXT_COLOR_BITS);
  target_0203734c(&canvas, &characters, gFont, 0, 0);
  characters.methods->clear(&characters, BAR_TEXT_BACKGROUND);
  const char *text = scene->barText;
  if (text)
    NNSi_G2dTextCanvasDrawTaggedText(&canvas, 2, 1, BAR_TEXT_COLOR, text, MeasureMessageGlyph, 0,
                    NNSi_G2dGetTextDirection(canvas.font));
  CopyCanvasToVram(&scene->barImages[1], BAR_TEXT_TARGET, BAR_TEXT_VRAM);
  SceneCallback next = gSceneSteps[SCENE_STEP_REFRESH_TILES];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  widget->callbackA4 = next;
}
