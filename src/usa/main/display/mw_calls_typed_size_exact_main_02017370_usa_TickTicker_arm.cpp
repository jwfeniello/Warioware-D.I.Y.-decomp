/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawNextHelpTextCharacter main_02017370_usa_TickTicker
#define HandleHelpTextColorTag target_0200b7d4
#define DrawOrientedText target_020175e4
#define GetUtf8SequenceLength target_020011ec
#define MemCopyBytes target_020a8c44
#define GetTextMaxLineWidth target_0200b738
/* NAMES END */
#include "wwdiy/scene.h"

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

/* NNSG2dCharCanvas's ClearArea method (SceneCharCanvas.methods + 8). */
typedef void (*ClearAreaFn)(SceneCharCanvas *canvas, int color, int x, int y, int width,
                            int height);

/* The text state HandleHelpTextColorTag reads and updates for a control
 * code; only the text pointer and the colour are used here. */
struct GlyphState {
    u8 pad0[0x10];
    const u8 *ptr; /* +0x10 */
    u8 pad14[8];
    s32 color;     /* +0x1c */
    u8 pad20[4];
};
struct Frame {
    GlyphState st;  /* retail sp+0x08 */
    char buf[0x20]; /* retail sp+0x2c: one UTF-8 character */
};

extern "C" void HandleHelpTextColorTag(int c, GlyphState *st);
extern "C" int GetUtf8SequenceLength(const u8 *s);
extern "C" void MemCopyBytes(void *dst, const void *src, int n);
extern "C" void DrawOrientedText(SceneTextCanvas *canvas, int x, int y, int color, int flags,
                                 char *s);
extern "C" int GetTextMaxLineWidth(u32 font, int a, char *s);

/* Message control code: the next byte is skipped and the code is passed
 * to HandleHelpTextColorTag, which probably changes the colour. */
#define TEXT_CODE_COLOR 0x1a
#define HELP_TEXT_COLOR 2
#define HELP_TEXT_Y 3
/* NNSi_G2dTextCanvasDrawText flags for the help text. */
#define HELP_TEXT_DRAW_FLAGS 0x209
#define CLEAR_COLOR 1

#define CLEAR_AREA(help) (*(ClearAreaFn *)((const u8 *)(help)->charCanvas.methods + 8))
#define CLEAR_COLUMN(x, w) \
    (CLEAR_AREA(help)(&help->charCanvas, CLEAR_COLOR, (x), 0, (w), help->heightTiles << 3))

/* Draws the next piece of a help text at the pen (penX) and moves the pen
 * right, wrapping at the 512-pixel BG: each call clears a 32-pixel column
 * at the pen and draws the next UTF-8 character of `text` (control code
 * 0x1A and its byte first go to HandleHelpTextColorTag). At the end of the
 * text the colour returns to 2 and 12 blank columns follow; after them
 * `finished` is set and the text starts again from its first character.
 * What wraps past x 512 is drawn again at the left of the BG. */
extern "C" void DrawNextHelpTextCharacter(SceneHelpText *help) {
    Frame f;
    const u8 *text = (const u8 *)help->text;
    if (text == 0)
        return;
    s32 at = help->textIndex;
    if (at < 0) {
        /* A blank column after the end of the text. */
        help->textIndex = at + 1;
        if (at + 1 == 0)
            help->finished = 1;
        {
            s32 x = help->penX;
            s32 h = help->heightTiles << 3;
            int w = x + HELP_TEXT_COLUMN <= HELP_TEXT_WIDTH ? HELP_TEXT_COLUMN
                                                             : HELP_TEXT_WIDTH - x;
            CLEAR_AREA(help)(&help->charCanvas, CLEAR_COLOR, x, 0, w, h);
        }
        help->penX += HELP_TEXT_COLUMN;
        if (help->penX > HELP_TEXT_WIDTH) {
            help->penX -= HELP_TEXT_WIDTH;
            CLEAR_COLUMN(0, HELP_TEXT_COLUMN);
        }
        return;
    }
    const u8 *p = text + at;
    if (*(s8 *)p == 0) {
        help->color = HELP_TEXT_COLOR;
        help->textIndex = -HELP_TEXT_END_COLUMNS;
        return;
    }
    f.st.ptr = p;
    f.st.color = help->color;
    while (*f.st.ptr != 0) {
        int c = *f.st.ptr;
        if (c == TEXT_CODE_COLOR) {
            f.st.ptr++;
            help->textIndex += *f.st.ptr;
            HandleHelpTextColorTag(c, &f.st);
        } else {
            int n = GetUtf8SequenceLength(f.st.ptr);
            MemCopyBytes(f.buf, (const u8 *)help->text + help->textIndex, n);
            help->textIndex += n;
            f.buf[n] = 0;
            break;
        }
    }
    help->color = f.st.color;
    {
        s32 x = help->penX;
        s32 h = help->heightTiles << 3;
        int w = x + HELP_TEXT_COLUMN <= HELP_TEXT_WIDTH ? HELP_TEXT_COLUMN : HELP_TEXT_WIDTH - x;
        CLEAR_AREA(help)(&help->charCanvas, CLEAR_COLOR, x, 0, w, h);
    }
    DrawOrientedText(&help->textCanvas, help->penX, HELP_TEXT_Y, help->color,
                     HELP_TEXT_DRAW_FLAGS, f.buf);
    s32 x = help->penX;
    int advance = GetTextMaxLineWidth((u32)help->font, 0, f.buf);
    help->penX = help->penX + advance;
    if (help->penX > HELP_TEXT_WIDTH) {
        help->penX -= HELP_TEXT_WIDTH;
        CLEAR_COLUMN(0, HELP_TEXT_COLUMN);
        DrawOrientedText(&help->textCanvas, x - HELP_TEXT_WIDTH, HELP_TEXT_Y, help->color,
                         HELP_TEXT_DRAW_FLAGS, f.buf);
    }
}
