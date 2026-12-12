/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizePromptToText main_020388fc_usa_SizePromptToText
#define GetTextMaxLineWidth target_0200b738
#define CountTextLines target_0200b788
#define SetSelectionPromptLayout target_02038880
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a0a38[];
int GetTextMaxLineWidth(u8 *, int, const void *),
    CountTextLines(u8 *, int, const void *);
void SetSelectionPromptLayout(u8 *, short, short, unsigned short, unsigned short, short,
                     short, unsigned short, unsigned short, u8 *, const void *,
                     unsigned short, int, u8, int, short, short);
}

extern "C" void SizePromptToText(
    u8 *scene, u8 *layer, const void *text, unsigned short tile, u8 enabled,
    short enterAction, short exitAction, int padding) {
  int halfWidth = GetTextMaxLineWidth(target_021a0a38, 0, text) / 16 + 2;
  int textHeight = CountTextLines(target_021a0a38, 0, text) * 16 - 3;
  if (halfWidth < 7)
    halfWidth = 7;
  int halfHeight = (textHeight + padding + 23) / 16;
  int inset = (halfHeight * 16 - padding - textHeight) / 2;
  int outerWidth = halfWidth + 1, outerHeight = halfHeight + 1;
  SetSelectionPromptLayout(scene, 15 - halfWidth, 11 - halfHeight, outerWidth * 2,
                  outerHeight * 2, 16 - halfWidth, 12 - halfHeight,
                  halfWidth * 2, halfHeight * 2, layer, text, tile, inset,
                  enabled, 2, enterAction, exitAction);
}