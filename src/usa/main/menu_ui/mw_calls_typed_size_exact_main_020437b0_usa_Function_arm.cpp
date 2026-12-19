/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMessageWindow main_020437b0_usa_Function
#define DrawMessageWindowFrame target_02043b68
#define HandleTextColorModeTag target_0200b8a0
#define gTouchInput target_020c97d8
#define gKeyInput target_020c975c
#define WasTouchPressed target_020059d8
#define PlaySoundEffect target_02005ba4
#define ClampByteMax target_02043a90
#define ReadMessageGlyph target_02042ebc
#define ClearMessageWindow target_02043d28
#define MessageWindowNewLine target_02043d08
#define DrawOrientedTaggedText target_0200bf04
#define MeasureTextLine target_0200b678
#define QueueCanvasToVram target_01ff87cc
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

extern "C" {
extern u8 gTouchInput[];
extern u8 gKeyInput[];
int WasTouchPressed(void *);
void PlaySoundEffect(void *, int);
/* Redraws the window's frame `width` columns wide (-1: closed). */
void DrawMessageWindowFrame(MessageWindow *, int width);
void ClampByteMax(u8 *, int);
int ReadMessageGlyph(const char *, s8 *, u8 *color, MenuMessageCommand *, void *);
void HandleTextColorModeTag();
void ClearMessageWindow(MessageWindow *);
void MessageWindowNewLine(MessageWindow *);
void DrawOrientedTaggedText(SceneTextCanvas *, int, int, int, s8 *, void *, int);
int MeasureTextLine(void *, int, s8 *, int);
void QueueCanvasToVram(CanvasSurface *, int, int);

/* The message window's update. After `delay` frames it grows (open) or
 * shrinks MESSAGE_WINDOW_OPEN_STEP columns a frame; once fully open it
 * types one character every `speed` frames (all at once while `skip`).
 * A touch or A sets `skip`, or ends a pause with MESSAGE_SOUND_CONTINUE.
 * Tags: 0 clears the window, 1 pauses. Text below pen y
 * MESSAGE_WINDOW_BOTTOM is not drawn. */
void UpdateMessageWindow(MessageWindow *window) {
  int columns = MESSAGE_WINDOW_COLUMNS;
  if (window->wide != 0)
    columns = MESSAGE_WINDOW_WIDE_COLUMNS;
  if (MESSAGE_WINDOW_BITS(window)->stopped)
    return;
  if (WasTouchPressed(gTouchInput) != 0 || (*(u32 *)(gKeyInput + 4) & 1)) {
    if (!MESSAGE_WINDOW_BITS(window)->paused) {
      MESSAGE_WINDOW_BITS(window)->skip = 1;
    } else {
      PlaySoundEffect(window->sound, MESSAGE_SOUND_CONTINUE);
      MESSAGE_WINDOW_BITS(window)->paused = 0;
    }
  }
  /* The flags are read once as a word and tested with shifts (bit 3
   * paused, bit 1 open, bit 2 done); bit-field reads compile differently. */
  u32 flags = window->flags;
  if ((u32)(flags << 28) >> 31) {
    MESSAGE_WINDOW_BITS(window)->skip = 0;
    return;
  }
  if (window->delay >= 0) {
    if (--window->delay >= 0)
      return;
    if (!MESSAGE_WINDOW_BITS(window)->open)
      return;
    if (window->width >= columns)
      return;
    DrawMessageWindowFrame(window, window->width);
    return;
  }
  if ((u32)(flags << 30) >> 31) {
    int width = window->width;
    if (width < columns - 2) {
      window->width = width + MESSAGE_WINDOW_OPEN_STEP;
      ClampByteMax(&window->width, (u8)(columns - 2));
      DrawMessageWindowFrame(window, window->width);
      return;
    }
    if ((u32)(flags << 29) >> 31)
      return;
    const u8 *text = (const u8 *)window->text.text;
    if (text == 0)
      return;
    s8 *cur = (s8 *)(text + window->position);
    if (cur == 0 || *cur == 0) {
      MESSAGE_WINDOW_BITS(window)->done = 1;
      return;
    }
    s8 glyph[MESSAGE_GLYPH_SIZE];
    MenuMessageCommand command;
    do {
      command.kind = MESSAGE_NO_COMMAND;
      command.more = 0;
      window->position += ReadMessageGlyph((const char *)cur, glyph, &window->color, &command, (void *)HandleTextColorModeTag);
      switch (command.kind) {
      case BALLOON_TAG_CLEAR:
        ClearMessageWindow(window);
        break;
      case BALLOON_TAG_WAIT_PRESS:
        MESSAGE_WINDOW_BITS(window)->paused = 1;
        break;
      case BALLOON_TAG_CENTER:
        break;
      case 0x12:
        break;
      }
    } while (command.more != 0);
    if (command.kind != MESSAGE_NO_COMMAND)
      return;
    if (glyph[0] == 0) {
      MESSAGE_WINDOW_BITS(window)->done = 1;
      return;
    }
    if (glyph[0] == MESSAGE_NEWLINE)
      MessageWindowNewLine(window);
    if (window->penY >= MESSAGE_WINDOW_BOTTOM)
      return;
    DrawOrientedTaggedText(&window->textCanvas, window->penX + 2, window->penY, window->color, glyph,
                    (void *)HandleTextColorModeTag, 0);
    window->penX += MeasureTextLine(gFont, 2, glyph, 0);
    QueueCanvasToVram(&window->image, MESSAGE_WINDOW_TARGET, MESSAGE_WINDOW_VRAM);
    window->wait = window->speed;
  } else {
    /* Closing: shrink, redrawing at -1 once closed. */
    int width = window->width;
    if (width == 0)
      return;
    int n = width - MESSAGE_WINDOW_OPEN_STEP;
    DrawMessageWindowFrame(window, n <= 0 ? -1 : n);
    if (n < 0)
      n = 0;
    if (n > columns - 2)
      n = columns - 2;
    window->width = n;
  }
}
}
