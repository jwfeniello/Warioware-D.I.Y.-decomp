/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawThreadPosts ov009_021e06fc_usa_Function
#define SetControlVisibility target_0200ea20
#define DrawOrientedTaggedText target_0200bf04
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define GetMessageString target_0200c3cc
#define HandleResourceChunk1AAlt target_0200bd84
#define SetEntryAnimation target_02011960
#define MemClear target_020b68d0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
#include "wwdiy/message_board.h"

extern "C" {
extern u8 gFont[];
extern u8 gMessageBank[];
int GetSpriteTileNumber(void *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
s8 *GetMessageString(void *, int);
void HandleResourceChunk1AAlt(void);
void DrawOrientedTaggedText(TextCanvas *, int, int, int, s8 *, void (*)(void), void *);
void SetEntryAnimation(void *, int, int);
void SetControlVisibility(void *, int);
void MemClear(void *, int);
}

/* The state DrawOrientedTaggedText fills while it draws: word 1 holds the
 * value of the text's [[2:...]] tag (BOARD_MESSAGE_* in message_board.h),
 * word 2 the drawn width. */
struct Metrics {
  s32 v[10];
};

/* Draws thread `thread` into the thread window on the top screen: the
 * title, centred in its sprite; for each post (up to four, until an empty
 * text) the author's name and picture; the posts' texts, one under the
 * other, into the postText image; then shows the sprites of the posts
 * there are, hides the others, and places the posts' sprites with the
 * balloons sized by the number of lines. */
extern "C" void DrawThreadPosts(MessageBoard *board, int thread) {
  /* The canvases and metrics are separate locals per call, as in the
   * retail stack frame. */
  CharCanvas a;
  TextCanvas b;
  Metrics c;
  CharCanvas d;
  TextCanvas e;
  Metrics f;
  s32 lines[BOARD_POSTS];
  CharCanvas h;
  TextCanvas i;
  Metrics j;
  CharCanvas k;
  TextCanvas l;
  Metrics m;
  int count;
  s8 *str;
  u8 *vramp;
#define vram ((u32)vramp)

  int t0 = GetSpriteTileNumber(board->detailTitle.image);
  vramp = (u8 *)SCENE_SUB_OBJ_VRAM;
  NNS_G2dCharCanvasInitForOBJ1D(&a, (u8 *)(vram + t0 * SCENE_OBJ_TILE_BYTES), 0x14, 2, MENU_CHAR_COLORMODE_16);
  a.methods->clear(&a, 0);
  NNS_G2dTextCanvasInit(&b, &a, gFont, 0, 1);
  DrawOrientedTaggedText(&b, 0, 4, 1, GetMessageString(gMessageBank, thread + BOARD_MESSAGE_TITLE),
                  HandleResourceChunk1AAlt, &c);
  /* Centre the title (160 pixels wide) on x 128. */
  board->detailTitle.x = ((u32)(0xa0 - c.v[2]) >> 1) + 0x80;

  count = 0;
  for (int n = 0; n < BOARD_POSTS; n++) {
    str = GetMessageString(gMessageBank, BOARD_MESSAGE_AUTHOR(thread, n));
    if (str == 0 || *str == 0)
      break;
    NNS_G2dCharCanvasInitForOBJ1D(&d, (u8 *)(vram + GetSpriteTileNumber((u8 *)&board->detail[BOARD_DETAIL_AUTHOR_NAME + n] + 0xc8) * SCENE_OBJ_TILE_BYTES), 6, 2, MENU_CHAR_COLORMODE_16);
    d.methods->clear(&d, 0);
    NNS_G2dTextCanvasInit(&e, &d, gFont, 0, 1);
    DrawOrientedTaggedText(&e, 1, 4, 1, str, HandleResourceChunk1AAlt, &f);
    int picture = (s16)f.v[1];
    if (picture < 0)
      picture = 0;
    if (picture >= BOARD_AUTHOR_PICTURES)
      picture = BOARD_AUTHOR_PICTURES - 1;
    SetEntryAnimation(&board->detail[BOARD_DETAIL_AUTHOR_PICTURE + n], 0, picture);
    count++;
  }

  for (int n = 0; n < BOARD_POSTS; n++) {
    if (n < count) {
      SetControlVisibility(&board->detail[BOARD_DETAIL_POST_FRAME + n], 1);
      SetControlVisibility(&board->detail[BOARD_DETAIL_AUTHOR_NAME + n], 1);
      SetControlVisibility(&board->detail[BOARD_DETAIL_AUTHOR_PICTURE + n], 1);
      SetControlVisibility(&board->detail[BOARD_DETAIL_POST_BALLOON + n], 1);
    } else {
      SetControlVisibility(&board->detail[BOARD_DETAIL_POST_FRAME + n], 0);
      SetControlVisibility(&board->detail[BOARD_DETAIL_AUTHOR_NAME + n], 0);
      SetControlVisibility(&board->detail[BOARD_DETAIL_AUTHOR_PICTURE + n], 0);
      SetControlVisibility(&board->detail[BOARD_DETAIL_POST_BALLOON + n], 0);
    }
  }

  /* First pass: each post's number of lines, from its tag. */
  MemClear(lines, 0x10);
  for (int n = 0; n < count; n++) {
    str = GetMessageString(gMessageBank, BOARD_MESSAGE_POST(thread, n));
    if (str == 0 || *str == 0)
      continue;
    NNS_G2dCharCanvasInitForOBJ1D(&h, (u8 *)(vram + GetSpriteTileNumber(board->postText.image) * SCENE_OBJ_TILE_BYTES), BOARD_POST_TEXT_WIDTH, BOARD_POST_TEXT_HEIGHT, MENU_CHAR_COLORMODE_16);
    NNS_G2dTextCanvasInit(&i, &h, gFont, 0, 1);
    DrawOrientedTaggedText(&i, 5, 3, 1, str, HandleResourceChunk1AAlt, &j);
    lines[n] = j.v[1];
  }

  /* Second pass: the texts, one under the other; a one-line post is
   * moved down by 6 and followed by 5 more pixels. */
  int y = 2;
  NNS_G2dCharCanvasInitForOBJ1D(&k, (u8 *)(vram + GetSpriteTileNumber(board->postText.image) * SCENE_OBJ_TILE_BYTES), BOARD_POST_TEXT_WIDTH, BOARD_POST_TEXT_HEIGHT, MENU_CHAR_COLORMODE_16);
  k.methods->clear(&k, 0);
  NNS_G2dTextCanvasInit(&l, &k, gFont, 0, 0);
  for (int n = 0; n < count; n++) {
    str = GetMessageString(gMessageBank, BOARD_MESSAGE_POST(thread, n));
    if (lines[n] < 2)
      y += 6;
    DrawOrientedTaggedText(&l, 5, y, 1, str, HandleResourceChunk1AAlt, &m);
    y = (lines[n] - 1) * BOARD_POST_LINE_HEIGHT + y + 0x14;
    if (lines[n] < 2)
      y += 5;
  }

  /* The posts' sprites, from y BOARD_POST_TOP. */
  int top = BOARD_POST_TOP;
  for (int n = 0; n < count; n++) {
    board->detail[BOARD_DETAIL_POST_BALLOON + n].y = top;
    board->detail[BOARD_DETAIL_POST_FRAME + n].y = top - 2;
    board->detail[BOARD_DETAIL_AUTHOR_PICTURE + n].y = top;
    board->detail[BOARD_DETAIL_AUTHOR_NAME + n].y = top - 3;
    if (lines[n] < 2) {
      SetEntryAnimation(&board->detail[BOARD_DETAIL_POST_BALLOON + n], 0, 0);
      top += BOARD_POST_SPACING;
    } else {
      SetEntryAnimation(&board->detail[BOARD_DETAIL_POST_BALLOON + n], 0, lines[n] - 2);
      top += (lines[n] - 2) * BOARD_POST_LINE_HEIGHT + BOARD_POST_SPACING;
    }
  }
}
