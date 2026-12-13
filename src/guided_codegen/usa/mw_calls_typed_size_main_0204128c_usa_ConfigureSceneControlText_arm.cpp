/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCaseHeader main_0204128c_usa_ConfigureSceneControlText
#define SetLetterAndNumberSprites target_02041808
#define GetCharacterSpriteWidth target_020406a0
#define DrawDateTimeSprites target_020419f4
#define GetControlTextId target_02042cfc
#define LayoutCaseFront target_02041be4
#define DrawAlignedSpriteLabel target_02041598
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SetTextPositionOffset target_020424a0
#define GetTextMaxLineWidth target_0200b738
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

/* CreationHeader fields (not yet named in wwdiy/save.h). */
#define HEADER_TITLE 0x48          /* the title, cut at 0x5A */
#define HEADER_TITLE_END 0x5a
#define HEADER_DESIGN 0xa6
#define HEADER_STICKER 0xa7
#define HEADER_COLOR 0xa8
#define HEADER_ACCENT_COLOR 0xa9

extern "C" {
/* A value per kind passed to SetLetterAndNumberSprites. */
extern signed char target_020b8038[];
void LayoutCaseFront(CreationCase *), SetLetterAndNumberSprites(CreationCase *, int, int, u8 *),
    DrawDateTimeSprites(CreationCase *, void *, int, int, int),
    DrawAlignedSpriteLabel(CreationCase *, void *, u8 *, int, int, int, int, int, int, int),
    SetControlVisibility(void *, int), SetEntryAnimation(void *, int, int),
    SetTextPositionOffset(CreationCase *, void *, int);
int GetControlTextId(CreationCase *, u8 *), GetCharacterSpriteWidth(int),
    GetTextMaxLineWidth(u8 *, int, u8 *);
}

/* Draws a creation's header on the case: takes the colours, design and
 * sticker from it (a special design, 8, sets them all to 8), draws the
 * package layout, then by kind: a game gets the letter and number sprites
 * in the accent colour's style; a comic its title on titleLabel and
 * sprite228 right-aligned beside it (56 less the title's width) and the
 * same sprites in the main colour's style. Records are drawn by
 * DrawSceneControlLabel. */
extern "C" void DrawCaseHeader(CreationCase *box,
                                                            u8 *header) {
  if (!header)
    return;
  box->color = header[HEADER_COLOR] % 8;
  box->accentColor = header[HEADER_ACCENT_COLOR] % 8;
  box->design = header[HEADER_DESIGN] % 9;
  box->sticker = header[HEADER_STICKER] % 8;
  if (box->design == CASE_DESIGN_SPECIAL) {
    box->color = 8;
    box->accentColor = 8;
    box->sticker = 8;
  }
  LayoutCaseFront(box);
  switch (box->kind) {
  case 0: {
    SetLetterAndNumberSprites(box, box->accentColor,
                    target_020b8038[box->kind], header);
    int count = GetControlTextId(box, header);
    int alternate = GetCharacterSpriteWidth(box->accentColor) == 1;
    DrawDateTimeSprites(box, box->letterSprites, count, (u8)alternate, 1);
    break;
  }
  case 2: {
    int style = GetCharacterSpriteWidth(box->color);
    if (box->titleLabel) {
      header[HEADER_TITLE_END] = 0;
      DrawAlignedSpriteLabel(box, box->titleLabel, header + HEADER_TITLE, 8, 2,
                      style, 0, 0, 1, 0);
    }
    if (box->sprite228) {
      SetControlVisibility(box->sprite228, 1);
      SetEntryAnimation(box->sprite228, 0, style == 1);
      header[HEADER_TITLE_END] = 0;
      int width = GetTextMaxLineWidth(gFont, 0, header + HEADER_TITLE);
      SetTextPositionOffset(box, box->sprite228, 56 - width);
    }
    SetLetterAndNumberSprites(box, box->color,
                    target_020b8038[box->kind], header);
    int count = GetControlTextId(box, header);
    int alternate = GetCharacterSpriteWidth(box->color) == 1;
    DrawDateTimeSprites(box, box->letterSprites, count, (u8)alternate, 1);
    break;
  }
  }
}
