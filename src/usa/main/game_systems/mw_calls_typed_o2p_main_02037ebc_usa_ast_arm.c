/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptWindowText main_02037ebc_usa_ast
#define DrawCenteredTaggedText target_0200bea0_a7
#define HandleTextColorModeTag target_0200b8a0
/* NAMES END */
#include "wwdiy/scene.h"

/* (canvas, centre x, y, colour, message, tag callback, its argument): draws
 * a message centred on x; returns its left edge. */
extern int DrawCenteredTaggedText(SceneTextCanvas *, int, int, int, int, void *, int);
/* The tag callback of the message drawing. */
extern void HandleTextColorModeTag();
/* NNS_G2dTextCanvasInit: (text canvas, character canvas, font, spacing x, y). */
extern void target_0203734c_a5(SceneTextCanvas *, SceneCharCanvas *, void *, int, int);
/* NNS_G2dCharCanvasInitForBG: (canvas, characters, width, height, colour
 * bits). */
extern void target_0208b098_a5(SceneCharCanvas *, void *, int, int, int);
/* The character canvas methods: [1] clears the canvas to a colour. */
typedef void (*CanvasMethod)(SceneCharCanvas *, int);

#define TEXT_COLOR_BITS 4
#define LINE_SPACING 4

/* Draws a prompt message into `characters` (width x height BG
 * characters): clears them to `background` and draws `message` with
 * `font`, centred, at y top + 1, colour 1 (ConfigurePromptWindow passes
 * SceneBase.textTop, textWidth, textHeight and textBackground). */
void DrawPromptWindowText(int top, unsigned short width, unsigned short height, int message,
                          int *characters, int *font, int background)
{
  SceneCharCanvas canvas;
  SceneTextCanvas text;
  target_0208b098_a5(&canvas, characters, width, height, TEXT_COLOR_BITS);
  target_0203734c_a5(&text, &canvas, font, 0, LINE_SPACING);
  ((CanvasMethod *) canvas.methods)[1](&canvas, background);
  DrawCenteredTaggedText(&text, width * 8 / 2, top + 1, 1, message, (void *) HandleTextColorModeTag, 0);
}
