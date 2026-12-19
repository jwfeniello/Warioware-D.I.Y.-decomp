/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawStoreRows ov005_021f478c_usa_Function
#define SetControlVisibility target_0200ea20
#define DecodeStoreDate target_021eff84
#define _s32_div_f target_020b3f68
#define CopyWideDigit target_021deb70
#define GetMessageString target_0200c3cc
#define CopyWideSpace target_021debb4
#define gMessageBank target_021a2760
#define IsWithinLastWeek target_021efa98
#define GetWeeklyDate target_021f0a24
#define GetBigNameDate target_021f0b84
#define DrawBoardText target_02201974
#define IsWindowClosed target_02202b90
#define IsStoreListScrolling target_021f2d08
#define ParseDateText target_021de888
#define CopyTilemapCellRange target_02008fc8
#define GetStoreCellGame target_021f5b68
#define GetStoreGameHeader target_021f5bb4
#define GetStoreGameState target_021f5c58
#define SetShelfMediaLook target_0203d36c
#define IsStoreGameOwned target_021f5cd0
#define SetSpriteAnimationIndex target_0200aa2c
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define gCenterStoreRows target_02203af8
#define gCenterStoreColumns target_02203aec
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center.h"
typedef unsigned long long u64;

extern "C" int IsWindowClosed(CenterScene *);
extern "C" int IsStoreListScrolling(CenterScene *);
extern "C" void ParseDateText(int *year, int *month, int *day, char *text);
extern "C" int IsWithinLastWeek(CenterScene *, int year, int month, int day);
extern "C" void SetControlVisibility(void *, int visible);
extern "C" char *GetMessageString(void *, int id);
extern "C" void CopyTilemapCellRange(BgLayer *, int toCell, BgLayer *from, int fromCell, int cells);
extern "C" int GetStoreCellGame(CenterScene *, int cell);
extern "C" CreationHeader *GetStoreGameHeader(CenterScene *, int item);
extern "C" int GetStoreGameState(CenterScene *, int item);
extern "C" void SetShelfMediaLook(ShelfMedia *, CreationHeader *, int kind);
extern "C" int IsStoreGameOwned(CenterScene *, int item);
extern "C" u8 *GetWeeklyDate(CenterScene *, int item);
extern "C" u8 *GetBigNameDate(CenterScene *, int item);
extern "C" void DecodeStoreDate(CenterScene *, int *year, int *month, int *day, u8 *date);
extern "C" void SetSpriteAnimationIndex(void *, int animation);
extern "C" void DrawBoardText(CenterScene *, char *text, int x, int y, int align, int color);
extern "C" u64 _s32_div_f(int number, int divisor); /* quotient low, remainder high */
extern "C" void CopyWideDigit(char *, int digit);
extern "C" void CopyWideSpace(char *);
extern "C" void QueueCanvasToVramDmaCopy(void *, int target, int from, int to, int size);

extern "C" CenterWork *gCenterWork;
extern "C" signed char gCenterStoreRows[]; /* rows of a shelf shown: {3, 3, 2} */
extern "C" signed char gCenterStoreColumns[]; /* games in a row: {2, 1, 2} */
extern "C" u8 gMessageBank[];

#define ROW_HEIGHT 40
#define COLUMN_WIDTH 0x72
#define CELLS 8
/* The store's part of the work block, seen from CenterWork + 0x364 as the
 * code does. */
#define STORE_BASE 0x364
#define STORE ((CenterStore *)(base + (OFFSET_OF(CenterWork, store) - STORE_BASE)))

/* The order the compiler gave the locals whose address is taken. */
struct Locals {
    int day;
    int month;
    int newDay;
    int newMonth;
    int newYear;
    int themeDay;
    int themeMonth;
    int themeYear;
    char dateText[0x20];
};

/* Draws the rows of the store's list that are on the screen (one more while
 * it scrolls): for each game its cartridge, title, the maker (themes) or the
 * date it came ("mm/dd"), and the mark "Now Loading" (88) or "NEW" (102,
 * for a week). A game out of stock shows "Out of Stock" (0x0700a7), one
 * still loading "????????????" (0x0700a9). Does nothing while storeListDirty
 * is clear; without `draw` it only places the sprites. Returns 1 when it
 * drew. */
extern "C" int DrawStoreRows(CenterScene *scene, int draw, int force)
{
    Locals l;
    u8 *base;
    int firstRow, isBigNames, isThemes, scrolling, tab, count, rows, columns;
    BgLayer *rowImage;
    int scroll, themeIsNew, top, bottom, rowCells;
    char *loadingText, *noDateText, *outOfStockText;
    int rowsDrawn, cells;
    int columnX, cellY, itemX, itemY, cellX, cellWidth;
    int row;

    if (scene->storeListDirty == 0 && force == 0) {
        return 0;
    }
    if (IsWindowClosed(scene) == 0 && force == 0) {
        return 0;
    }
    base = (u8 *)gCenterWork + STORE_BASE;
    firstRow = STORE->row;
    if (firstRow < 0) {
        firstRow = 0;
    }
    isBigNames = gCenterWork->store.tab == CENTER_TAB_BIG_NAMES;
    isThemes = gCenterWork->store.tab == CENTER_TAB_THEMES;
    scrolling = IsStoreListScrolling(scene);
    tab = STORE->tab;
    count = STORE->itemCount;
    rows = gCenterStoreRows[tab];
    columns = gCenterStoreColumns[tab];
    rowImage = 0;
    if (draw != 0) {
        /* three pictures of a row: full, with one game, empty */
        if (tab == CENTER_TAB_WEEKLY) {
            rowImage = &scene->screens[CENTER_SCREEN_NTD_H1];
        } else if (tab == CENTER_TAB_BIG_NAMES) {
            rowImage = &scene->screens[CENTER_SCREEN_NTD_N1];
        } else if (tab == CENTER_TAB_THEMES) {
            rowImage = &scene->screens[CENTER_SCREEN_NTD_T1];
        }
    }
    scroll = STORE->scrollOffset;
    themeIsNew = 0;
    if (isThemes && gCenterWork->store.themeCount != 0) {
        CenterWork *work = gCenterWork;
        l.themeYear = CENTER_YEAR_BASE;
        l.themeMonth = 1;
        l.themeDay = 1;
        ParseDateText(&l.themeYear, &l.themeMonth, &l.themeDay,
                          (char *)work + OFFSET_OF(CenterWork, store.themeFiles) +
                              STORE->theme * sizeof(CenterNdFile) + CENTER_FILE_DATE);
        themeIsNew = IsWithinLastWeek(scene, l.themeYear, l.themeMonth, l.themeDay);
    }
    {
        int listTop = gCenterWork->store.tab == CENTER_TAB_THEMES ? 0x58 : 0x35;
        int origin = (isThemes ? 0x58 : 0x30) - scroll;
        top = listTop - origin;
        bottom = 0xa6 - origin;
    }
    if (draw != 0) {
        int i;
        CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
        for (i = 0; i < CELLS; i++) {
            SetControlVisibility((u8 *)scene->storeRows + i * sizeof(MenuSprite), 0);
            SetControlVisibility((u8 *)scene->storeItems + i * sizeof(ShelfMedia), 0);
            SetControlVisibility((u8 *)scene->storeLoadingMarks + i * sizeof(MenuSprite), 0);
            SetControlVisibility((u8 *)scene->storeRowSprites + i * sizeof(MenuSprite), 0);
        }
    }
    rowCells = (gMainBg3.format == 1 ? 1 : 2) * 0xa0;
    loadingText = 0;
    noDateText = 0;
    outOfStockText = 0;
    if (draw != 0) {
        loadingText = GetMessageString(gMessageBank, CENTER_MESSAGE(0xA9));
        noDateText = GetMessageString(gMessageBank, CENTER_MESSAGE(0xA8));
        outOfStockText = GetMessageString(gMessageBank, CENTER_MESSAGE(0xA7));
    }
    rowsDrawn = rows + (scroll != 0 ? 1 : 0);
    cells = rowsDrawn * columns;
    columnX = columns == 1 ? COLUMN_WIDTH : 0;
    cellX = 0x76 - (columns == 1 ? 0 : COLUMN_WIDTH / 2);
    cellWidth = columns == 1 ? COLUMN_WIDTH : COLUMN_WIDTH / 2;
    cellY = (isThemes ? 0x28 : 0) + 0x46;
    itemX = (columns == 1 ? COLUMN_WIDTH : 0) + 0x15;
    itemY = (isThemes ? 0x28 : 0) + 0x49;

    for (row = 0; row < rowsDrawn; row++) {
        int rowCell = row * columns;
        int first = firstRow * columns + rowCell;
        int textX, textY, rowOffset;
        short rowY, rowItemY, rowNameY;
        int column;

        if (draw != 0) {
            int background; /* 0 full, 1 one game, 2 empty */
            if (first >= count) {
                background = isBigNames ? 1 : 2;
            } else {
                background = first + columns > count ? 1 : 0;
            }
            CopyTilemapCellRange(&gMainBg3, rowCells * row, rowImage, rowCells * background, rowCells);
        }
        textX = columnX + 0x25;
        rowOffset = row * ROW_HEIGHT - scroll;
        textY = row * ROW_HEIGHT + 0xa;
        rowY = cellY + rowOffset;
        rowItemY = itemY + rowOffset;
        rowNameY = cellY + 9 + rowOffset;

        for (column = 0; column < columns; column++) {
            int place = first + column;
            int item, isLoading, isOut, hasHeader, cell, state;
            CreationHeader *header;

            if (place >= STORE->itemCount) {
                break;
            }
            item = GetStoreCellGame(scene, place - STORE->row * columns);
            header = GetStoreGameHeader(scene, item);
            state = GetStoreGameState(scene, item);
            isLoading = state == CENTER_GAME_LOADING;
            isOut = state == CENTER_GAME_OUT_OF_STOCK;
            hasHeader = header != 0;
            cell = column + rowCell;
            if (cell < CELLS && cell < cells) {
                short x = cellX + column * COLUMN_WIDTH;
                short mediaX;
                MenuSprite *sprite; /* the row's touch area, its cartridge, its mark, the name */
                int visible, animation;

                if (!scrolling) {
                    sprite = (MenuSprite *)((u8 *)scene->storeRows + cell * sizeof(MenuSprite));
                    SetControlVisibility(sprite, hasHeader);
                    sprite->x = x;
                    sprite->y = rowY;
                    *(u16 *)&sprite->touchWidth = (u16)cellWidth;
                }
                mediaX = itemX + column * COLUMN_WIDTH;
                sprite = (MenuSprite *)((u8 *)scene->storeItems + cell * sizeof(ShelfMedia));
                SetControlVisibility(sprite, hasHeader);
                if (hasHeader && header != 0) {
                    sprite->x = mediaX;
                    sprite->y = rowItemY;
                    SetShelfMediaLook((ShelfMedia *)sprite, header, SAVE_KIND_GAME);
                    /* ShelfMedia.bit0: the player has it */
                    ((u8 *)sprite)[0x172] = (((u8 *)sprite)[0x172] & ~1) |
                                           (IsStoreGameOwned(scene, item) & 1);
                }
                sprite = (MenuSprite *)((u8 *)scene->storeLoadingMarks + cell * sizeof(MenuSprite));
                visible = 1;
                animation = 0x58; /* "Now Loading" */
                if (!isLoading) {
                    if (isOut) {
                        visible = 0;
                    } else {
                        int isNew = 0;
                        int t;
                        l.newYear = 0;
                        l.newMonth = 1;
                        l.newDay = 1;
                        t = STORE->tab;
                        if (t == CENTER_TAB_WEEKLY) {
                            DecodeStoreDate(scene, &l.newYear, &l.newMonth, &l.newDay,
                                              GetWeeklyDate(scene, item));
                        } else if (t == CENTER_TAB_BIG_NAMES) {
                            DecodeStoreDate(scene, &l.newYear, &l.newMonth, &l.newDay,
                                              GetBigNameDate(scene, item));
                        } else if (t == CENTER_TAB_THEMES) {
                            isNew = themeIsNew;
                        }
                        if (l.newYear != 0) {
                            isNew = IsWithinLastWeek(scene, l.newYear, l.newMonth, l.newDay);
                        }
                        if (isNew != 0) {
                            animation = 0x66; /* "NEW" */
                        } else {
                            visible = 0;
                        }
                    }
                }
                SetControlVisibility(sprite, visible);
                SetSpriteAnimationIndex(sprite->image, animation);
                sprite->x = mediaX;
                sprite->y = rowItemY;
                if (isBigNames) {
                    /* the maker's name: 5 tiles of each game, 0x1C5 empty */
                    u16 tile;
                    sprite = (MenuSprite *)((u8 *)scene->storeRowSprites + cell * sizeof(MenuSprite));
                    SetControlVisibility(sprite, (cell < cells && !isOut) ? 1 : 0);
                    sprite->x = 0x46;
                    sprite->y = rowNameY;
                    tile = (u16)((hasHeader ? (item + 1) * 5 : 0) + 0x1c5);
                    sprite->attributes = (sprite->attributes & 0xfc00) | (tile & 0x3ff);
                }
            }
            if (draw != 0) {
                int y = textY;
                int indent = 0;
                char *text;
                if (textY + 9 >= top && textY < bottom) {
                    if (isLoading) {
                        text = loadingText;
                    } else if (isOut) {
                        text = outOfStockText;
                    } else {
                        header->title[SAVE_GAME_NAME_BYTES - 1] = 0;
                        text = (char *)header->title;
                    }
                    DrawBoardText(scene, text, textX, textY, 0, 1);
                }
                if (isThemes) {
                    y += 0xf;
                } else {
                    y += 0xd;
                    indent = 6;
                }
                if (y + 9 >= top && y < bottom) {
                    if (isThemes) {
                        if (isLoading) {
                            text = loadingText;
                        } else if (isOut) {
                            text = loadingText;
                        } else {
                            header->author[SAVE_NAME_BYTES - 1] = 0;
                            text = (char *)header->author;
                        }
                    } else if (isLoading || isOut) {
                        text = noDateText;
                    } else {
                        int t;
                        u64 digits;
                        l.month = 1;
                        l.day = 1;
                        t = STORE->tab;
                        if (t == CENTER_TAB_WEEKLY) {
                            DecodeStoreDate(scene, 0, &l.month, &l.day, GetWeeklyDate(scene, item));
                        } else if (t == CENTER_TAB_BIG_NAMES) {
                            DecodeStoreDate(scene, 0, &l.month, &l.day, GetBigNameDate(scene, item));
                        }
                        if (l.month >= 10) {
                            digits = _s32_div_f(l.month, 10);
                            CopyWideDigit(l.dateText, (int)digits);
                        } else {
                            CopyWideSpace(l.dateText);
                        }
                        digits = _s32_div_f(l.month, 10);
                        CopyWideDigit(l.dateText + 3, (int)(digits >> 32));
                        CopyWideSpace(l.dateText + 6);
                        if (l.day >= 10) {
                            digits = _s32_div_f(l.day, 10);
                            CopyWideDigit(l.dateText + 9, (int)digits);
                        } else {
                            CopyWideSpace(l.dateText + 9);
                        }
                        digits = _s32_div_f(l.day, 10);
                        CopyWideDigit(l.dateText + 0xc, (int)(digits >> 32));
                        l.dateText[0xf] = 0;
                        text = l.dateText;
                    }
                    DrawBoardText(scene, text, textX + indent, y, 0, 1);
                }
            }
            textX += COLUMN_WIDTH;
        }
    }

    if (draw != 0) {
        /* Uploads only the tile rows that are on the screen, and scrolls the
         * rows' two layers. */
        int offset = STORE->scrollOffset;
        int from = (offset / 8) << 10;
        int y;
        QueueCanvasToVramDmaCopy(&scene->text28BD8, 0x16, from, from + 0x20, ((isThemes ? 2 : 3) * 5 + 1) << 10);
        y = scroll + (isThemes ? -0x58 : -0x30);
        gScreens[SCREEN_MAIN].bgScroll[2][1] = y;
        gScreens[SCREEN_MAIN].bgScroll[3][1] = y;
        scene->storeListDirty = 0;
    }
    return 1;
}
