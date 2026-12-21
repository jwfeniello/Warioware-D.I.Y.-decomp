#include "wwdiy/menu_ui.h"
#include "wwdiy/widget.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern unsigned char gPlayerName[];
extern unsigned char gSaveBrand[];

void DestructImageBuffer(CanvasSurface *surface);
void ReleaseImageBuffer(CanvasSurface *surface);
void DestructSoundPlayer(void *sound);
void DestructTilemap(BgLayer *map);
void ReleaseTilemapCells(BgLayer *map);
void FillTilemapSequence(BgLayer *map, u32 x, u32 y, u32 tile, u32 width, u32 height);
int GetBackgroundLayerIndex(int target);
void FreeTextStringBuffer(MenuTextBuffer *text);
void ExpandTextMarkers(MenuTextBuffer *text, const char *source);
void SetMessageArg(MenuTextBuffer *text, int index, const void *string);
short GetDisplayObjectX(void *control);
short GetDisplayObjectY(void *control);
int FindShelfSlotUnderPen(Shelf *shelf, int x, int y);
void ShowCaseLengthDigits(CreationCase *box, int kind);
void PlaceCaseTitle(CreationCase *box, MenuSprite *sprite);
void PlaceCaseAuthorLabel(CreationCase *box, MenuSprite *sprite);
void PlaceCaseTitleMark(CreationCase *box, MenuSprite *sprite, int x);
void PlaceCaseBrandLabel(CreationCase *box, MenuSprite *sprite);
void PlaceCaseOriginLabel(CreationCase *box, MenuSprite *sprite);
void PlaceCaseLengthDigits(CreationCase *box, MenuSprite *minutes, MenuSprite *tens,
                                MenuSprite *ones);
void MapCaseImage(CreationCase *box, int x, int y, int width, int height, int palette,
                             int tile);

typedef struct OamEntryWords {
    u32 words[2];
} OamEntryWords;

/* Copies an OAM entry: the shelf items' drawing builds some more from the
 * ones of the item's cell. */
void CopyOamEntry(OamEntryWords *to, const OamEntryWords *from) {
    to->words[0] = from->words[0];
    to->words[1] = from->words[1];
}

/* Limit a value in place to [minimum, maximum]; returns its address. */
u8 *ClampU8(u8 *value, u32 minimum, u32 maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
    return value;
}

u32 *ClampU32(u32 *value, u32 minimum, u32 maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
    return value;
}

/* The shelf slot a dragged item is over, from the item's place on the
 * screen. */
int FindShelfSlotAt(Shelf *shelf, MenuSprite *item) {
    short x = GetDisplayObjectX(item);
    short y = GetDisplayObjectY(item);

    if (item->parent != 0) {
        x += GetDisplayObjectX(item->parent);
        y += GetDisplayObjectY(item->parent);
    }
    return FindShelfSlotUnderPen(shelf, x, y);
}

#define CASE_TEXT_DARK 1
#define CASE_TEXT_LIGHT 14

/* The text colour that can be read on a package of colour `color` (0-7). */
int GetCaseTextColor(int color) {
    int textColor;

    switch (color) {
    case 2:
    case 4:
    case 5:
    case 7:
        textColor = CASE_TEXT_LIGHT;
        break;
    default:
        textColor = CASE_TEXT_DARK;
        break;
    }
    return textColor;
}

/* The BG characters of a case that are drawn at run time, after those of
 * its file. */
#define CASE_CHART_TILE 0x300              /* CreationCase.image138, the bar chart */
#define CASE_CHART_PALETTE 5
#define CASE_PREVIEW_TILE 0x2A0            /* CreationCase.image110, the picture */
#define CASE_TITLE_TILE 0x3C0              /* CreationCase.titleImage */

/* Map the picture, and the title, of a case into a rectangle of its BG: x
 * and y in pixels, width and height in tiles. */
void MapCasePicture(CreationCase *box, int x, int y, int width, int height, u8 palette) {
    MapCaseImage(box, x, y, width, height, palette, CASE_PREVIEW_TILE);
}

void MapCaseTitle(CreationCase *box, int x, int y, int width, int height, u8 palette) {
    MapCaseImage(box, x, y, width, height, palette, CASE_TITLE_TILE);
}

/* Maps the bar chart of the back of a case into its BG. */
void MapCaseChart(CreationCase *box) {
    int layer = GetBackgroundLayerIndex(box->layer);

    FillTilemapSequence(&gBgLayers[layer], 3, 4,
                        (CASE_CHART_PALETTE << TILE_PALETTE_SHIFT) | CASE_CHART_TILE,
                        CASE_CHART_COLUMNS, CASE_CHART_ROWS);
}

/* The byte offset of a case's picture in its BG characters. */
int GetCasePictureOffset(void) {
    return CASE_PREVIEW_TILE * 32;
}

/* Sets the part of the screen a case is cut off at when it scrolls. */
void SetCaseClipRect(CreationCase *box, int left, int right, int top, int bottom) {
    box->clipLeft = left;
    box->clipRight = right;
    box->clipTop = top;
    box->clipBottom = bottom;
}

/* Give a case the scene's sprites for its title, author, sprite228 (a
 * comic's), brand and origin, and put each in its place; null for none. */
void SetCaseTitleSprite(CreationCase *box, MenuSprite *sprite) {
    box->caseTitle = sprite;
    if (sprite != 0) {
        PlaceCaseTitle(box, sprite);
    }
}

void SetCaseAuthorSprite(CreationCase *box, MenuSprite *sprite) {
    box->caseAuthor = sprite;
    if (sprite != 0) {
        PlaceCaseAuthorLabel(box, sprite);
    }
}

void SetCaseTitleMark(CreationCase *box, MenuSprite *sprite) {
    box->sprite228 = sprite;
    if (sprite != 0) {
        PlaceCaseTitleMark(box, sprite, 0);
    }
}

void SetCaseBrandSprite(CreationCase *box, MenuSprite *sprite) {
    box->caseBrand = sprite;
    if (sprite != 0) {
        PlaceCaseBrandLabel(box, sprite);
    }
}

void SetCaseOriginSprite(CreationCase *box, MenuSprite *sprite) {
    box->caseOriginLabel = sprite;
    if (sprite != 0) {
        PlaceCaseOriginLabel(box, sprite);
    }
}

/* Gives a case the three digits of a record's length, puts them in their
 * places and shows them if the case is a record's. */
void SetCaseLengthDigits(CreationCase *box, MenuSprite *minutes, MenuSprite *tens,
                          MenuSprite *ones) {
    box->lengthDigits[0] = minutes;
    box->lengthDigits[1] = tens;
    box->lengthDigits[2] = ones;
    PlaceCaseLengthDigits(box, box->lengthDigits[0], box->lengthDigits[1], ones);
    ShowCaseLengthDigits(box, box->kind);
}

/* Gives a case the sprite that marks one bar of the chart on its back. */
void SetCaseChartMark(CreationCase *box, MenuSprite *mark) {
    box->backSprite2AC = mark;
}

/* The message window's destructor. */
MessageWindow *DestructMessageWindow(MessageWindow *window) {
    ReleaseImageBuffer(&window->image);
    ReleaseTilemapCells(&window->tilemap);
    DestructSoundPlayer(window->sound);
    FreeTextStringBuffer(&window->text);
    DestructTilemap(&window->tilemap);
    DestructImageBuffer(&window->image);
    return window;
}

/* Frees the message window's image and frame. */
void ReleaseMessageWindow(MessageWindow *window) {
    ReleaseImageBuffer(&window->image);
    ReleaseTilemapCells(&window->tilemap);
}

/* Limits a byte in place; returns its address. */
u8 *ClampByteMax(u8 *value, u32 maximum) {
    if (*value > maximum) {
        *value = maximum;
    }
    return value;
}

#define MESSAGE_WINDOW_BACKGROUND 2        /* canvas colour */
#define CLEAR_CANVAS(window) \
    ((const MenuCharCanvasMethods *)(window)->charCanvas.methods) \
        ->clear(&(window)->charCanvas, MESSAGE_WINDOW_BACKGROUND)

/* Opens the message window `delay` frames from now, empty. */
void OpenMessageWindow(MessageWindow *window, int delay) {
    window->delay = delay;
    MESSAGE_WINDOW_BITS(window)->open = 1;
    CLEAR_CANVAS(window);
}

/* Closes it `delay` frames from now. */
void CloseMessageWindow(MessageWindow *window, int delay) {
    window->delay = delay;
    MESSAGE_WINDOW_BITS(window)->open = 0;
}

/* The markers of a message that stand for texts of the save file. */
#define MESSAGE_ARG_PLAYER 12
#define MESSAGE_ARG_BRAND 16

/* Starts typing a message in the window from the beginning, with the
 * player's and the brand's name filled in. */
void SetMessageWindowText(MessageWindow *window, const char *text) {
    const void *player = gPlayerName;

    MESSAGE_WINDOW_BITS(window)->done = 0;
    SetMessageArg(&window->text, MESSAGE_ARG_PLAYER, player);
    SetMessageArg(&window->text, MESSAGE_ARG_BRAND, gSaveBrand);
    ExpandTextMarkers(&window->text, text);
    window->position = 0;
    window->wait = 0;
    window->speed = 0;
    window->penX = 0;
    window->penY = 0;
    window->color = 1;
    CLEAR_CANVAS(window);
}

/* Clears the window's text and goes on writing at the top left (a clear tag
 * in the message). Returns 0. */
int ClearMessageWindow(MessageWindow *window) {
    CLEAR_CANVAS(window);
    window->penX = 0;
    window->penY = 0;
    return 0;
}
