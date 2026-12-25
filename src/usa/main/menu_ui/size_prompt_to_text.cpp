typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 gFont[];
int GetTextMaxLineWidth(u8 *font, int spacing, const void *text);
int CountTextLines(u8 *font, int spacing, const void *text);
void SetPromptLayout(u8 *scene, short x, short y, u16 width, u16 height,
                     short textX, short textY, u16 textWidth, u16 textHeight,
                     u8 *tiles, const void *text, u16 textFirstTile, int textTop,
                     u8 darkenBehindPrompt, int textBackground, short openSound, short closeSound);
}

#define SCREEN_CENTER_X 16
#define SCREEN_CENTER_Y 12
#define LINE_HEIGHT 16
#define PROMPT_TEXT_BACKGROUND 2

/* Lays out the scene's prompt window around a text, in the middle of the
 * screen: wide enough for the longest line (14 tiles at least), high enough
 * for its lines plus `padding` pixels, which callers use to make room for
 * buttons. `tiles` is the window's frame, `firstTile` the first character of
 * the text. The caller opens it. */
extern "C" void SizePromptToText(u8 *scene, u8 *tiles, const void *text, u16 firstTile,
                                 u8 darkenBehindPrompt, short openSound, short closeSound, int padding) {
    /* All sizes in tiles, from the middle of the screen to the edge */
    int halfWidth = GetTextMaxLineWidth(gFont, 0, text) / 16 + 2;
    int textHeight = CountTextLines(gFont, 0, text) * LINE_HEIGHT - 3;
    int halfHeight = (textHeight + padding + 23) / 16;
    int textTop = (halfHeight * 16 - padding - textHeight) / 2;
    if (halfWidth < 7)
        halfWidth = 7;
    /* The frame is one tile wide on each side of the text area. */
    SetPromptLayout(scene, SCREEN_CENTER_X - (halfWidth + 1), SCREEN_CENTER_Y - (halfHeight + 1),
                    (halfWidth + 1) * 2, (halfHeight + 1) * 2,
                    SCREEN_CENTER_X - halfWidth, SCREEN_CENTER_Y - halfHeight, halfWidth * 2, halfHeight * 2,
                    tiles, text, firstTile, textTop, darkenBehindPrompt, PROMPT_TEXT_BACKGROUND,
                    openSound, closeSound);
}
