/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectLabelText ov019_021f17e0_usa_DrawSpriteLabel
#define gFont target_021a0a38
#define NNSi_G2dGetTextDirection target_02037360
#define QueueCanvasToVram target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
/* NAMES END */
typedef unsigned char u8;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
#include "wwdiy/microgame_editor.h"
#define SCENE_OFFSET(member) ((int)&((MicrogameEditor *)0)->member)
struct Direction {
  signed char x, y;
};
extern "C" {
extern u8 gFont[];  /* probably the font */
Direction NNSi_G2dGetTextDirection(void *);
/* Probably NNS_G2dTextCanvasInit(canvas, chars, font, hSpace, vSpace). */
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
void QueueCanvasToVram(u8 *, int, int);
}
extern "C" {
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
}

/* Draws `text` in `color` into objectImages[object] (an 8 x 2 tile OBJ
 * canvas, cleared first; text at (32, 9), flags 0x212) and copies it to the
 * tiles of the label control's sprite. Callers pass an object's
 * controls25E00 entry and its name. */
extern "C" void DrawObjectLabelText(MicrogameEditor *editor, int object,
                                         EditorControl *label, const char *text,
                                         int color) {
  int tile = GetSpriteTileNumber(label->image);
  /* objectImages[object] is addressed as editor + object * 40 plus the
   * member offset, here and below; indexing the array compiles to a
   * different multiply. */
  u8 *slot = (u8 *)editor + object * sizeof(editor->objectImages[0]);
  CharCanvas chars;
  NNS_G2dCharCanvasInitForOBJ1D(&chars, ((CanvasSurface *)(slot + SCENE_OFFSET(objectImages)))->pixels, 8, 2, 4);
  chars.methods->clear(&chars, 0);
  TextCanvas canvas;
  target_0203734c(&canvas, &chars, gFont, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 32, 9, color, 0x212, text,
                  NNSi_G2dGetTextDirection(canvas.font));
  QueueCanvasToVram((u8 *)editor + SCENE_OFFSET(objectImages) + object * sizeof(editor->objectImages[0]), label->vramTarget,
                  tile << 7);
}
