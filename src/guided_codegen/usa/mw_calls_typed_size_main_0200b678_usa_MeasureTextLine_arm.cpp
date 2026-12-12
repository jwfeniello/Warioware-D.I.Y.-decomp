/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureTextLine main_0200b678_usa_MeasureTextLine
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Font {
  u16 *info;
  int (*next)(const u8 **);
};
extern "C" {
int NNS_G2dFontFindGlyphIndex(Font *, int);
signed char *NNS_G2dFontGetCharWidthsFromIndex(Font *, int);
}

extern "C" int MeasureTextLine(Font *font, int spacing,
                                                 const u8 *input,
                                                 const u8 **next) {
  const u8 *text = input;
  int width = 0;
  int (*read)(const u8 **) = font->next;
  int c;
  while ((c = read(&text)) != 0) {
    if (c == 10)
      break;
    if (c == 26) {
      text += *text - 1;
    } else {
      int glyph = NNS_G2dFontFindGlyphIndex(font, c);
      if (glyph == 65535)
        glyph = font->info[1];
      width += spacing + NNS_G2dFontGetCharWidthsFromIndex(font, glyph)[2];
    }
  }
  if (next)
    *next = c == 10 ? text : 0;
  if (width > 0)
    width -= spacing;
  return width;
}
