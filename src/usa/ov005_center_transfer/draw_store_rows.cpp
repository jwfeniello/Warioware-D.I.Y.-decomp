#include "wwdiy/center.h"

extern "C" {
int IsWindowClosed(CenterScene *);
bool IsStoreListScrolling(CenterScene *);
void ParseDateText(int *year, int *month, int *day, char *text);
int IsWithinLastWeek(CenterScene *, int year, int month, int day);
void SetControlVisibility(void *, u8 visible);
char *GetMessageString(void *, int id);
void CopyTilemapCellRange(BgLayer *, int toCell, BgLayer *from, int fromCell, int cells);
int GetStoreCellGame(CenterScene *, int cell);
CreationHeader *GetStoreGameHeader(CenterScene *, int item);
u8 GetStoreGameState(CenterScene *, int item);
void SetShelfMediaLook(ShelfMedia *, CreationHeader *, int kind);
bool IsStoreGameOwned(CenterScene *, int item);
u8 *GetWeeklyDate(CenterScene *, int item);
u8 *GetBigNameDate(CenterScene *, int item);
void DecodeStoreDate(CenterScene *, int *year, int *month, int *day, u8 *date);
void SetSpriteAnimationIndex(void *, short animation);
void DrawBoardText(CenterScene *, const char *text, int x, int y, int flags, u8 color);
void CopyWideDigit(char *, int digit);
void CopyWideSpace(char *);
void QueueCanvasToVramDmaCopy(void *, int target, int from, int to, int size);

extern CenterWork *gCenterWork;
extern signed char gCenterStoreRows[];    /* rows of a shelf shown: {3, 3, 2} */
extern signed char gCenterStoreColumns[]; /* games in a row: {2, 1, 2} */
extern u8 gMessageBank[];
}

#define ROW_HEIGHT 40
#define COLUMN_WIDTH 0x72 /* also the width of a shelf with one column */
#define TEXT_HEIGHT 9
#define CELLS 8
/* The dates are written in full-width characters of three bytes: "mm/dd". */
#define WIDE 3
/* Animations of the marks */
#define MARK_NOW_LOADING 0x58
#define MARK_NEW 0x66
/* The names of the Big Name Games' makers: 5 tiles for each game, the first
 * five are empty. */
#define NAME_TILES 5
#define FIRST_NAME_TILE 0x1c5
/* The text canvas begins at the second tile of its layer. */
#define TEXT_TILES 0x20
#define TILE_ROW 1024

#pragma always_inline on
static inline CenterStore *Store() { return &gCenterWork->store; }
static inline int ScrollOffset(const CenterStore *store) { return store->scrollOffset; }
static inline CenterNdFile *ThemeFile(int theme) { return &gCenterWork->store.themeFiles[theme]; }

static inline void SetPosition(MenuSprite *sprite, short x, short y) {
    sprite->x = x;
    sprite->y = y;
}

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
    u16 tile : 10, priority : 2, palette : 4;
};
static inline void SetTile(SpriteImage *image, u16 tile) {
    ((SpriteAttributes *)&image->attributes)->tile = tile;
}

static inline char *TitleOf(CreationHeader *header) {
    header->title[SAVE_GAME_NAME_BYTES - 1] = 0;
    return (char *)header->title;
}
static inline char *AuthorOf(CreationHeader *header) {
    header->author[SAVE_NAME_BYTES - 1] = 0;
    return (char *)header->author;
}

/* Draws the rows of the store's list that are on the screen (one more while
 * it scrolls): for each game its cartridge, title, the maker (themes) or the
 * date it came ("mm/dd"), and the mark "Now Loading" or "NEW" (for a week).
 * A game out of stock shows "Out of Stock" (0x0700a7), one still loading
 * "????????????" (0x0700a9). Does nothing while storeListDirty is clear;
 * without `draw` it only places the sprites. Returns 1 when it drew. */
extern "C" int DrawStoreRows(CenterScene *scene, int draw, int force) {
    if (!scene->storeListDirty && !force)
        return 0;
    if (!IsWindowClosed(scene) && !force)
        return 0;
    CenterStore *store = Store();
    int textFlags; /* set and used only when drawing */
    int firstRow = store->row;
    if (firstRow < 0)
        firstRow = 0;
    bool isBigNames = Store()->tab == CENTER_TAB_BIG_NAMES;
    bool isThemes = Store()->tab == CENTER_TAB_THEMES;
    bool scrolling = IsStoreListScrolling(scene);
    int tab = store->tab;
    int count = store->itemCount;
    int rows = gCenterStoreRows[tab];
    int columns = gCenterStoreColumns[tab];
    BgLayer *rowImage = 0; /* three pictures of a row: full, with one game, empty */
    if (draw) {
        switch (tab) {
        case CENTER_TAB_WEEKLY:
            rowImage = &scene->screens[CENTER_SCREEN_NTD_H1];
            break;
        case CENTER_TAB_BIG_NAMES:
            rowImage = &scene->screens[CENTER_SCREEN_NTD_N1];
            break;
        case CENTER_TAB_THEMES:
            rowImage = &scene->screens[CENTER_SCREEN_NTD_T1];
            break;
        }
    }
    int firstPlace = firstRow * columns;
    int scroll = ScrollOffset(store);
    int themeIsNew = 0;
    if (isThemes && Store()->themeCount != 0) {
        int year = CENTER_YEAR_BASE;
        int month = 1;
        int day = 1;
        ParseDateText(&year, &month, &day, ThemeFile(store->theme)->name + CENTER_FILE_DATE);
        themeIsNew = IsWithinLastWeek(scene, year, month, day);
    }

    /* The part of the canvas that the list's window shows */
    int listTop, listBottom;
    if (Store()->tab == CENTER_TAB_THEMES) {
        listTop = 0x58;
        listBottom = 0xa6;
    } else {
        listTop = 0x35;
        listBottom = 0xa6;
    }
    int origin = (isThemes ? 0x58 : 0x30) - scroll;
    int top = listTop - origin;
    int bottom = listBottom - origin;
    if (draw) {
        textFlags = 0;
        CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
        for (int i = 0; i < CELLS; i++) {
            SetControlVisibility(&scene->storeRows[i], 0);
            SetControlVisibility(&scene->storeItems[i], 0);
            SetControlVisibility(&scene->storeLoadingMarks[i], 0);
            SetControlVisibility(&scene->storeRowSprites[i], 0);
        }
    }
    const int rowCells = (gMainBg3.format == 1 ? 1 : 2) * 0xa0;
    char *loadingText = 0;
    char *noDateText = 0;
    char *outOfStockText = 0;
    if (draw) {
        loadingText = GetMessageString(gMessageBank, CENTER_MESSAGE(0xA9));
        noDateText = GetMessageString(gMessageBank, CENTER_MESSAGE(0xA8));
        outOfStockText = GetMessageString(gMessageBank, CENTER_MESSAGE(0xA7));
    }
    int rowsDrawn = rows + (scroll != 0 ? 1 : 0);
    int cells = rowsDrawn * columns;
    int columnX = columns == 1 ? COLUMN_WIDTH : 0;
    int cellX = 0x76 - (columns == 1 ? 0 : COLUMN_WIDTH / 2);
    int cellWidth = columns == 1 ? COLUMN_WIDTH : COLUMN_WIDTH / 2;
    int cellY = (isThemes ? 0x28 : 0) + 0x46;
    int itemX = (columns == 1 ? COLUMN_WIDTH : 0) + 0x15;
    int itemY = (isThemes ? 0x28 : 0) + 0x49;

    for (int row = 0; row < rowsDrawn; row++) {
        int first = firstPlace + row * columns;
        if (draw) {
            int background; /* 0 full, 1 one game, 2 empty */
            if (first >= count)
                background = isBigNames ? 1 : 2;
            else if (first + columns <= count)
                background = 0;
            else
                background = 1;
            CopyTilemapCellRange(&gMainBg3, rowCells * row, rowImage, rowCells * background, rowCells);
        }
        int textX = columnX + 0x25;
        for (int column = 0; column < columns; column++) {
            int place = first + column;
            if (place >= store->itemCount)
                break;
            const int item = GetStoreCellGame(scene, place - store->row * columns);
            CreationHeader *header = GetStoreGameHeader(scene, item);
            u8 state = GetStoreGameState(scene, item);
            bool isLoading = state == CENTER_GAME_LOADING;
            bool isOut = state == CENTER_GAME_OUT_OF_STOCK;
            bool hasHeader = header != 0;
            int cell = column + row * columns;
            if (cell < CELLS && cell < cells) {
                short x = cellX + column * COLUMN_WIDTH;
                short y = cellY + (row * ROW_HEIGHT - scroll);
                if (!scrolling) {
                    MenuSprite *area = &scene->storeRows[cell];
                    SetControlVisibility(area, hasHeader);
                    area->x = x;
                    area->y = y;
                    *(u16 *)&area->touchWidth = (u16)cellWidth;
                }

                x = itemX + column * COLUMN_WIDTH;
                y = itemY + (row * ROW_HEIGHT - scroll);
                ShelfMedia *media = &scene->storeItems[cell];
                SetControlVisibility(media, hasHeader);
                if (hasHeader && header) {
                    SetPosition(&media->sprite, x, y);
                    SetShelfMediaLook(media, header, SAVE_KIND_GAME);
                    media->owned = IsStoreGameOwned(scene, item);
                }

                MenuSprite *mark = &scene->storeLoadingMarks[cell];
                bool visible = true;
                short animation = MARK_NOW_LOADING;
                if (isLoading) {
                } else if (isOut) {
                    visible = false;
                } else {
                    int isNew = 0;
                    if (!isLoading && !isOut) {
                        int year = 0;
                        int month = 1;
                        int day = 1;
                        switch (store->tab) {
                        case CENTER_TAB_WEEKLY:
                            DecodeStoreDate(scene, &year, &month, &day, GetWeeklyDate(scene, item));
                            break;
                        case CENTER_TAB_BIG_NAMES:
                            DecodeStoreDate(scene, &year, &month, &day, GetBigNameDate(scene, item));
                            break;
                        case CENTER_TAB_THEMES:
                            isNew = themeIsNew;
                            break;
                        }
                        if (year != 0)
                            isNew = IsWithinLastWeek(scene, year, month, day);
                    }
                    if (isNew)
                        animation = MARK_NEW;
                    else
                        visible = false;
                }
                SetControlVisibility(mark, visible);
                SetSpriteAnimationIndex(&mark->image, animation);
                SetPosition(mark, x, y);

                if (isBigNames) {
                    MenuSprite *name = &scene->storeRowSprites[cell];
                    x = 0x46;
                    y = cellY + 9 + (row * ROW_HEIGHT - scroll);
                    SetControlVisibility(name, cell < cells && !isOut);
                    SetPosition(name, x, y);
                    SpriteImage *image = (SpriteImage *)&name->image;
                    SetTile(image, (!hasHeader ? 0 : (item + 1) * NAME_TILES) + FIRST_NAME_TILE);
                }
            }

            if (draw) {
                int indent = 0;
                int y = row * ROW_HEIGHT + 0xa;
                const char *text;
                if (y + TEXT_HEIGHT >= top && y < bottom) {
                    if (isLoading)
                        text = loadingText;
                    else if (isOut)
                        text = outOfStockText;
                    else
                        text = TitleOf(header);
                    DrawBoardText(scene, text, textX, y, textFlags, 1);
                }
                if (isThemes) {
                    y += 0xf;
                } else {
                    y += 0xd;
                    indent = 6;
                }
                if (y + TEXT_HEIGHT >= top && y < bottom) {
                    char dateText[0x20];
                    if (isThemes) {
                        if (isLoading)
                            text = loadingText;
                        else if (isOut)
                            text = loadingText;
                        else
                            text = AuthorOf(header);
                    } else if (isLoading || isOut) {
                        text = noDateText;
                    } else {
                        int month = 1;
                        int day = 1;
                        switch (store->tab) {
                        case CENTER_TAB_WEEKLY:
                            DecodeStoreDate(scene, 0, &month, &day, GetWeeklyDate(scene, item));
                            break;
                        case CENTER_TAB_BIG_NAMES:
                            DecodeStoreDate(scene, 0, &month, &day, GetBigNameDate(scene, item));
                            break;
                        case CENTER_TAB_THEMES:
                            break;
                        }
                        if (month >= 10)
                            CopyWideDigit(dateText, month / 10);
                        else
                            CopyWideSpace(dateText);
                        CopyWideDigit(dateText + WIDE, month % 10);
                        CopyWideSpace(dateText + 2 * WIDE);
                        if (day >= 10)
                            CopyWideDigit(dateText + 3 * WIDE, day / 10);
                        else
                            CopyWideSpace(dateText + 3 * WIDE);
                        CopyWideDigit(dateText + 4 * WIDE, day % 10);
                        dateText[5 * WIDE] = 0;
                        text = dateText;
                    }
                    DrawBoardText(scene, text, textX + indent, y, textFlags, 1);
                }
            }
            textX += COLUMN_WIDTH;
        }
    }

    if (draw) {
        /* Uploads only the tile rows that are on the screen, and scrolls the
         * rows' two layers. */
        int from = store->scrollOffset / 8 * TILE_ROW;
        int to = TEXT_TILES;
        to += from;
        QueueCanvasToVramDmaCopy(&scene->text28BD8, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, from, to,
                                 ((isThemes ? 2 : 3) * 5 + 1) * TILE_ROW);
        int y = scroll + (isThemes ? -0x58 : -0x30);
        gScreens[SCREEN_MAIN].bgScroll[2][1] = y;
        gScreens[SCREEN_MAIN].bgScroll[3][1] = y;
        scene->storeListDirty = 0;
    }
    return 1;
}
