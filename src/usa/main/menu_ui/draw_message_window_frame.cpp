#include "wwdiy/menu_ui.h"

extern "C" {
extern BgLayer gSubBg2;
void FillTilemapRange(BgLayer *, int tile), QueueCanvasToVram(CanvasSurface *, int target, int offset),
    CopyTilemapRectangle(BgLayer *, int x, int y, int width, int height, BgLayer *from, int, int),
    FillTilemapSequence(BgLayer *, int x, int y, int tile, int width, int height),
    SetTilemapCell(BgLayer *, int x, int y, int cell),
    FillTileRect_02008ec0(BgLayer *, int x, int y, int width, int height, int cell);
int GetTilemapCell(BgLayer *, int x, int y);
}

#define WINDOW_TOP 19 /* its first row; five rows high */
#define WINDOW_TEXT_TILE 0xD010 /* the canvas's first tile, palette 13 */

/* A text canvas's second virtual function fills it with one color. */
typedef void (*FillText)(SceneTextCanvas *, int color);
#define FILL_TEXT(window) (*(FillText **)((unsigned char *)(window) + 0x50))[1]

/* Draws the message window on sub BG2 open to `columns` columns (it grows and
 * shrinks by this, UpdateMessageWindow); a negative number clears the text
 * and shows nothing. Copies the whole frame, maps the text into it, then
 * moves the frame's right edge to the column where the window ends and
 * empties what is right of that. */
extern "C" void DrawMessageWindowFrame(MessageWindow *window, int columns) {
    BgLayer *bg = &gSubBg2;
    ((unsigned char *)bg)[0x10] = 1;
    FillTilemapRange(bg, 0);
    if (columns < 0) {
        FillText fill = FILL_TEXT(window);
        fill((SceneTextCanvas *)&window->charCanvas, 2);
        QueueCanvasToVram(&window->image, MESSAGE_WINDOW_TARGET, MESSAGE_WINDOW_VRAM);
        return;
    }
    unsigned char wide = window->wide;
    int left = 5;
    int width = MESSAGE_WINDOW_COLUMNS;
    int border = 3;
    if (wide)
        left = 0;
    if (wide)
        width = MESSAGE_WINDOW_WIDE_COLUMNS;
    if (wide)
        border = 1;
    CopyTilemapRectangle(bg, left, WINDOW_TOP, ((unsigned short *)&window->tilemap)[5],
                         ((unsigned short *)&window->tilemap)[6], &window->tilemap, 0, 0);
    int x = left + border;
    FillTilemapSequence(bg, x, WINDOW_TOP + 1, WINDOW_TEXT_TILE, width, MESSAGE_WINDOW_ROWS);
    unsigned right = border + (left + width);
    width = right - 1;
    SetTilemapCell(bg, columns + (x + 1), WINDOW_TOP, GetTilemapCell(bg, width, WINDOW_TOP));
    SetTilemapCell(bg, columns + (x + 1), WINDOW_TOP + 4, GetTilemapCell(bg, width, WINDOW_TOP + 4));
    for (int i = 0; i < 5; i++)
        SetTilemapCell(bg, columns + (x + 2), i + WINDOW_TOP, GetTilemapCell(bg, right, i + WINDOW_TOP));
    int end = columns + (x + 3);
    if (32 - end != 0)
        FillTileRect_02008ec0(bg, end, WINDOW_TOP, 32 - end, 5, 0);
}
