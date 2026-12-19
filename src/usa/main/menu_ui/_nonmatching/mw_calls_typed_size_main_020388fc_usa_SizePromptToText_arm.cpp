/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizePromptToText main_020388fc_usa_SizePromptToText
#define gFont target_021a0a38
#define GetTextMaxLineWidth target_0200b738
#define CountTextLines target_0200b788
#define SetPromptLayout target_02038880
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gFont[];
int GetTextMaxLineWidth(u8 *, int, const void *),
    CountTextLines(u8 *, int, const void *);
void SetPromptLayout(u8 *, short, short, unsigned short, unsigned short, short,
                     short, unsigned short, unsigned short, u8 *, const void *,
                     unsigned short, int, u8, int, short, short);
}

/* Lays out the scene's prompt window around a text, in the middle of the
 * screen: wide enough for the longest line (14 tiles at least), high enough
 * for its lines plus `padding` pixels, which callers use to make room for
 * buttons. `layer` is the window's frame, `tile` the first character of the
 * text, enterAction and exitAction the sounds. The caller opens it. */
extern "C" void SizePromptToText(
    u8 *scene, u8 *layer, const void *text, unsigned short tile, u8 enabled,
    short enterAction, short exitAction, int padding) {
  int halfWidth = GetTextMaxLineWidth(gFont, 0, text) / 16 + 2;
  int textHeight = CountTextLines(gFont, 0, text) * 16 - 3;
  if (halfWidth < 7)
    halfWidth = 7;
  int halfHeight = (textHeight + padding + 23) / 16;
  int inset = (halfHeight * 16 - padding - textHeight) / 2;
  int outerWidth = halfWidth + 1, outerHeight = halfHeight + 1;
  SetPromptLayout(scene, 15 - halfWidth, 11 - halfHeight, outerWidth * 2,
                  outerHeight * 2, 16 - halfWidth, 12 - halfHeight,
                  halfWidth * 2, halfHeight * 2, layer, text, tile, inset,
                  enabled, 2, enterAction, exitAction);
}