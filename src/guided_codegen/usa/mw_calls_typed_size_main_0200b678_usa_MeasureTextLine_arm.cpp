/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureTextLine main_0200b678_usa_MeasureTextLine
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
int NNS_G2dFontFindGlyphIndex(TextFont *, int);
signed char *NNS_G2dFontGetCharWidthsFromIndex(TextFont *, int);
}

/* Returns the width in pixels of the first line of `input` in `font`,
 * with `spacing` pixels between characters; tags take no room and a
 * character without a glyph is measured as the font's replacement glyph.
 * When `next` is given it gets the start of the next line, or null at the
 * end of the text. */
extern "C" int MeasureTextLine(TextFont *font, int spacing, const u8 *input, const u8 **next) {
  const u8 *text = input;
  int width = 0;
  int (*read)(const u8 **) = font->readChar;
  int c;
  while ((c = read(&text)) != 0) {
    if (c == TEXT_NEWLINE)
      break;
    if (c == TEXT_TAG) {
      /* `text` is at the tag's length byte, which counts TEXT_TAG. */
      text += *text - 1;
    } else {
      int glyph = NNS_G2dFontFindGlyphIndex(font, c);
      if (glyph == GLYPH_NONE)
        glyph = font->info[1];
      width += spacing + NNS_G2dFontGetCharWidthsFromIndex(font, glyph)[GLYPH_WIDTHS_ADVANCE];
    }
  }
  if (next)
    *next = c == TEXT_NEWLINE ? text : 0;
  if (width > 0)
    width -= spacing;
  return width;
}
