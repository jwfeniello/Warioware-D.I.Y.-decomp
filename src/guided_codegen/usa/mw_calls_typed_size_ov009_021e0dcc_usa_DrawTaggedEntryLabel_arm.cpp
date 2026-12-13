/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawThreadTitle ov009_021e0dcc_usa_DrawTaggedEntryLabel
#define DrawOrientedTaggedText target_0200bf04
#define InitCanvasSurface target_01ff82f0
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define HandleResourceChunk1AAlt target_0200bd84
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
#include "wwdiy/message_board.h"
/* The state DrawOrientedTaggedText fills while it draws: `tag` holds the
 * value of the text's [[2:...]] tag. */
struct LabelTagState {
  int state, tag;
  u8 remaining[32];
};
extern "C" {
void InitCanvasSurface(CanvasSurface *, int, int),
    NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
extern u8 gFont[], gMessageBank[], gBoardThreadStates[];
const char *GetMessageString(u8 *, int);
void HandleResourceChunk1AAlt(unsigned short, TagCallbackInfo *),
    DrawOrientedTaggedText(TextCanvas *, int, int, int, const char *, TagCallback,
                    void *);
}

/* Draws the title of thread `thread` into its 20 x 2-tile image
 * (titleImages) and keeps its tag as the thread's icon (0-6); marks the
 * title drawn, and shows the "new" mark if the thread is unread. Called
 * one thread a frame while the start screen shows, and by the setup. */
extern "C" void DrawThreadTitle(MessageBoard *board, int thread) {
  CharCanvas chars;
  TextCanvas canvas;
  LabelTagState tag;
  InitCanvasSurface(&board->titleImages[thread], 20, 2);
  NNS_G2dCharCanvasInitForOBJ1D(&chars, board->titleImages[thread].pixels, 20, 2, MENU_CHAR_COLORMODE_16);
  chars.methods->clear(&chars, 0);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 1);
  const char *text = GetMessageString(gMessageBank, BOARD_MESSAGE_TITLE + thread);
  DrawOrientedTaggedText(&canvas, 0, 4, 1, text, HandleResourceChunk1AAlt, &tag);
  int icon = (short)tag.tag;
  if (icon < 0)
    icon = 0;
  if (icon >= BOARD_ICONS)
    icon = BOARD_ICONS - 1;
  board->titleIcons[thread] = icon;
  board->titleDrawn[thread] = 1;
  if (gBoardThreadStates[thread] == BOARD_THREAD_UNREAD)
    board->threadNew[thread] = 1;
  else
    board->threadNew[thread] = 0;
}
