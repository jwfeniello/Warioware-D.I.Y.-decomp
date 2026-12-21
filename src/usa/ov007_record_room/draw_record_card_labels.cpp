#include "wwdiy/record_player.h"
typedef unsigned char u8;
typedef void (*Clear)(u8 *, int);
extern "C" {
/* data_021a0a30: a second font, used for card[RECORD_CARD_TEXT35]. */
extern u8 gFont[], target_021a0a30[];
void DrawSpriteText_0203753c(void *, char *), NNS_G2dCharCanvasInitForOBJ1D(u8 *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(u8 *, u8 *, u8 *, int, int),
    DrawOrientedText(u8 *, int, int, int, int, char *),
    SetSpriteAnimationIndex(void *, short), SetControlVisibility(void *, int),
    SetEntryAnimation(void *, int, int), ConstructImageBuffer(CanvasSurface *),
    InitCanvasSurface(CanvasSurface *, int, int), FormatCaseBrand(u8 *, char *, int),
    CopyCanvasToVram(CanvasSurface *, int, int), DestructImageBuffer(CanvasSurface *);
int GetSpriteTileNumber(void *);
}

/* Fills the card of the loaded record (sub engine): its title, text48,
 * the unknownA5 animation and text35, the tempo, the song option, and the
 * title image made for the list. Each text is cut at its field's end first.
 * `outer`, `context`, `inner` and `label` are NitroSystem char and text
 * canvases (SceneCharCanvas, SceneTextCanvas of wwdiy/scene.h); slot 1 of a
 * char canvas's methods clears it. */
extern "C" void DrawRecordCardLabels(RecordPlayer *player) {
  RecordFile *rec = player->record;
  rec->title[sizeof(rec->title) - 1] = 0;
  DrawSpriteText_0203753c(&player->card[RECORD_CARD_TITLE], rec->title);
  int t = GetSpriteTileNumber(player->card[RECORD_CARD_TEXT48].image);
  u8 outer[24];
  NNS_G2dCharCanvasInitForOBJ1D(outer, (u8 *)SCENE_SUB_OBJ_VRAM + t * SCENE_OBJ_TILE_BYTES, 8, 2, 4);
  (*(Clear **)(outer + 20))[1](outer, 0);
  u8 context[16];
  NNS_G2dTextCanvasInit(context, outer, gFont, 0, 1);
  rec = player->record;
  rec->text48[sizeof(rec->text48) - 1] = 0;
  DrawOrientedText(context, 32, 9, 1, 0x212, rec->text48);
  SetSpriteAnimationIndex(player->card[RECORD_CARD_TEMPO].image,
                          (short)((u8)player->record->song.tempo + RECORD_TEMPO_ANIMATION));
  /* The option byte is read unsigned; (u8)song.option in a test still
   * compiles to a signed load. */
  if (((u8 *)player->record)[RECORD_SONG_OPTION_OFFSET]) {
    SetSpriteAnimationIndex(player->card[RECORD_CARD_OPTION].image, 71);
    SetControlVisibility(&player->card[RECORD_CARD_OPTION], 1);
  } else {
    SetSpriteAnimationIndex(player->card[RECORD_CARD_OPTION].image, 72);
    SetControlVisibility(&player->card[RECORD_CARD_OPTION], 0);
  }
  SetEntryAnimation(&player->card[RECORD_CARD_A5], player->record->unknownA5, 0);
  if (!player->record->unknownA5) {
    CanvasSurface buffer;
    ConstructImageBuffer(&buffer);
    InitCanvasSurface(&buffer, 8, 4);
    int tile = GetSpriteTileNumber(player->card[RECORD_CARD_TEXT35].image);
    u8 inner[24];
    NNS_G2dCharCanvasInitForOBJ1D(inner, buffer.pixels, 8, 4, 4);
    (*(Clear **)(inner + 20))[1](inner, 0);
    u8 label[16];
    NNS_G2dTextCanvasInit(label, inner, target_021a0a30, 0, 2);
    rec = player->record;
    rec->text35[sizeof(rec->text35) - 1] = 0;
    u8 text[256];
    FormatCaseBrand(text, rec->text35, 1);
    DrawOrientedText(label, 32, 16, 14, 0x412, (char *)text);
    CopyCanvasToVram(&buffer, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, tile * SCENE_OBJ_TILE_BYTES);
    SetControlVisibility(&player->card[RECORD_CARD_TEXT35], 1);
    DestructImageBuffer(&buffer);
  } else
    SetControlVisibility(&player->card[RECORD_CARD_TEXT35], 0);
  int row = player->current;
  int group = player->order[row];
  /* The entry is addressed from a byte pointer, as the retail code does;
   * player->playlist[group] compiles differently. */
  u8 *item = (u8 *)player + group * sizeof(RecordEntry);
  int slot = *(int *)(item + RECORD_PLAYER_PLAYLIST_OFFSET) * RECORD_BANK_SLOTS +
             *(int *)(item + RECORD_PLAYER_PLAYLIST_OFFSET + 4);
  CopyCanvasToVram(&player->cardTitles[slot], GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0x3000);
}
