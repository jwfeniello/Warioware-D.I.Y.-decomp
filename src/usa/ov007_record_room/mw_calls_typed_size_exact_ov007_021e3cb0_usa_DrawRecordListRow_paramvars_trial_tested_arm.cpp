/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordListRow ov007_021e3cb0_usa_DrawRecordListRow_v0
#define SetControlVisibility target_0200ea20
#define CopyCanvasToVram target_01ff8724
#define GetSpriteTileNumber target_0200aa84
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(void *, int),
    CopyCanvasToVram(CanvasSurface *, int, int);
int GetSpriteTileNumber(u8 *);
}

/* Draws row widget `row` of the list: the bank icon (by source and page),
 * the slot number (1-18, the tens digit only from 10 on) and the three
 * pieces of the record's title from rowTitles. A row past the end of the
 * playlist is hidden.
 * `slot` and `row` are reused for a widget pointer and a tile number, as in
 * the retail code; with separate variables it compiles differently. */
extern "C" void DrawRecordListRow(RecordPlayer *player, int row) {
  int item = player->rowItems[row];
  if (item >= player->playlistCount || item < 0) {
    SetControlVisibility(&player->list[RECORD_LIST_ICON + row], 0);
    SetControlVisibility(&player->list[RECORD_LIST_TENS + 2 * row], 0);
    SetControlVisibility(&player->list[RECORD_LIST_ONES + 2 * row], 0);
    SetControlVisibility(&player->list[RECORD_LIST_TITLE_A + row], 0);
    SetControlVisibility(&player->list[RECORD_LIST_TITLE_B + row], 0);
    SetControlVisibility(&player->list[RECORD_LIST_TITLE_C + row], 0);
    return;
  }
  int bank = player->playlist[item].bank;
  int slot = player->playlist[item].slot;
  short frame;
  if (player->recordBanks[bank].source == RECORD_SOURCE_BUILTIN)
    frame = player->recordBanks[bank].page + RECORD_ICON_BUILTIN;
  else
    frame = player->recordBanks[bank].page + RECORD_ICON_SAVED;
  RecordSprite *icon = &player->list[RECORD_LIST_ICON + row];
  SetSpriteAnimationIndex(icon->image, frame);
  SetControlVisibility(icon, 1);
  int number = slot + 1;
  int dr = 2 * row;
  RecordSprite *digit = &player->list[RECORD_LIST_ONES + dr];
  SetControlVisibility(digit, 1);
  if (number > 9)
    SetControlVisibility(&player->list[RECORD_LIST_TENS + dr], 1);
  else
    SetControlVisibility(&player->list[RECORD_LIST_TENS + dr], 0);
  SetSpriteAnimationIndex(digit->image, (short)(RECORD_SLOT_DIGIT_ANIMATION + number % 10));
  int rec = bank * RECORD_BANK_SLOTS + slot;
  RecordSprite *cell0 = &player->list[RECORD_LIST_TITLE_A + row];
  int tile0 = GetSpriteTileNumber(cell0->image);
  CopyCanvasToVram(&player->rowTitles[0][rec], GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, tile0 * SCENE_OBJ_TILE_BYTES);
  slot = (int)&player->list[RECORD_LIST_TITLE_B + row];
  int tile1 = GetSpriteTileNumber(((RecordSprite *)slot)->image);
  CopyCanvasToVram(&player->rowTitles[1][rec], GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, tile1 * SCENE_OBJ_TILE_BYTES);
  RecordSprite *cell2 = &player->list[RECORD_LIST_TITLE_C + row];
  row = GetSpriteTileNumber(cell2->image);
  CopyCanvasToVram(&player->rowTitles[2][rec], GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, row * SCENE_OBJ_TILE_BYTES);
  SetControlVisibility(cell0, 1);
  SetControlVisibility((RecordSprite *)slot, 1);
  SetControlVisibility(cell2, 1);
}
