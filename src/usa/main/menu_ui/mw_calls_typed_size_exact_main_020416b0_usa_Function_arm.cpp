/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCaseText main_020416b0_usa_Function
#define DrawCaseText_data_020b802c target_020b802c
#define FormatTwoLineText target_0202d44c
#define strcpy target_020ab428
#define DrawCaseTitleImage target_02041740
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern "C" {
/* Per kind: the fill colour, and the text's x and y on the case. */
extern const u8 DrawCaseText_data_020b802c[];
extern const s16 target_020b805c[];
extern const s16 target_020b8086[];
/* Formats `src` as two lines into `dst`. */
void FormatTwoLineText(void *src, void *dst);
void strcpy(void *dst, const void *src);
void DrawCaseTitleImage(void *, void *, int, int, int, int, int, int, int);

/* Puts a text into the case's text buffer, formatted as two lines when
 * `twoLines` is set (else copied), and draws it at the kind's position into the
 * title image, 16 x 3 characters. */
void DrawCaseText(CreationCase *box, void *src, int twoLines) {
  if (twoLines)
    FormatTwoLineText(src, box->text);
  else
    strcpy(box->text, src);
  s32 kind = box->kind;
  DrawCaseTitleImage(box, box->text, target_020b805c[kind], target_020b8086[kind], 0x10, 3,
                  DrawCaseText_data_020b802c[kind], 0x3b, 0x24c - 0x3b);
}
}
