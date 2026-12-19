/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawNoticePage ov005_021e452c_usa_stack_layout
#define DrawBoardText target_02201974
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define DrawNoticePage_data_02208454 target_02208454
#define FreeTextStringBuffer target_0200c05c
#define InitTextStringBuffer target_0200c034
#define QueueCanvasToVram target_01ff87cc
#define snprintf target_020ab05c
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
/* NAMES END */
#include "wwdiy/center_calls.h"
extern const char DrawNoticePage_data_02208454[];       /* "2" */
extern const char target_02208450[];       /* "%d" */
void *FreeTextStringBuffer(MenuTextBuffer *buffer);
void InitTextStringBuffer(MenuTextBuffer *buffer);
void QueueCanvasToVram(void *canvas, int target, int vram);
void snprintf(char *text, unsigned int size, const char *format, int number);
/* Text flags (NNSi_G2dTextCanvasDrawText): centred, left and, for the page
 * number, centred at the bottom, probably. */
#define TEXT_TITLE 0x211
#define TEXT_BODY 0x209
#define TEXT_PAGE 0x411

/* Draws a page of the notice (or of the challenge's) into text28BD8: the
 * title, the text, and "page / 2". The line distance is 0 meanwhile. */
void DrawNoticePage(CenterScene *scene, int title, int text) {
  MenuTextBuffer pageText;
  char number[16];
  unsigned int lineSpacing;

  ((void (**)(void *, int))scene->text28BD8.charCanvas.methods)[1](&scene->text28BD8.charCanvas, 0);
  lineSpacing = scene->text28BD8.textCanvas.verticalSpacing;
  scene->text28BD8.textCanvas.verticalSpacing = 0;
  DrawBoardText(scene, GetMessageString(gMessageBank, title), 0x80, 8, TEXT_TITLE, 2);
  DrawBoardText(scene, GetMessageString(gMessageBank, text), 8, 0x18, TEXT_BODY, 2);
  InitTextStringBuffer(&pageText);
  snprintf(number, 0x10U, target_02208450, scene->noticePage + 1);
  SetMessageArg(&pageText, 6, number);
  SetMessageArg(&pageText, 7, DrawNoticePage_data_02208454);
  ExpandTextMarkers(&pageText, GetMessageString(gMessageBank, CENTER_MESSAGE(0x99)));  /* "{6} / {7}" */
  DrawBoardText(scene, pageText.text, 0x80, 0x96, TEXT_PAGE, 2);
  FreeTextStringBuffer(&pageText);
  scene->text28BD8.textCanvas.verticalSpacing = lineSpacing;
  QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
}
