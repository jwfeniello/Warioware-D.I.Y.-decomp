/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuCategoryControlVisibility ov002_021ea710_usa_m2c_sweep_sp2p4_natural_o2p
#define CompareScoreRecords ov002_021ebe98_usa_m2c_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gShopEntryHome target_021a2b67
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
M2C_UNK SetControlVisibility();
M2C_UNK SetEntryAnimation();
extern s32 gShopBooth;
extern s32 gShopEntryMode;
extern u8 gShopEntryHome;

/* Shows the arrows of the booth view that lead to another booth: up from
 * the bottom row, down from the top row, left from the right column and
 * right from the left column (left and right also when entered in mode 1
 * or 2 with data_021a2b67 set; up and down only in entry mode 0). Shows
 * each arrow's mark with it (the shifts test MENU_CONTROL_VISIBLE, bit 3;
 * a mask compiles differently), sets the marks' animations from the booth's
 * column and row, and resets the arrows' animations. */
void SetMenuCategoryControlVisibility(ShopScene *scene) {
    s32 showUp;
    s32 showDown;
    s32 showLeft;
    s32 showRight;
    s32 showUpMark;
    s32 showDownMark;
    s32 showLeftMark;
    s32 showRightMark;
    s32 arrow;

    if ((gShopEntryMode == 0) && ((s32) gShopBooth >= 2)) {
        showUp = 1;
    } else {
        showUp = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_UP], showUp);
    if ((gShopEntryMode == 0) && ((s32) gShopBooth < 2)) {
        showDown = 1;
    } else {
        showDown = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_DOWN], showDown);
    if (((gShopEntryMode == 0) || (gShopEntryHome != 0)) && (gShopBooth & 1)) {
        showLeft = 1;
    } else {
        showLeft = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_LEFT], showLeft);
    if (((gShopEntryMode == 0) || (gShopEntryHome != 0)) && !(gShopBooth & 1)) {
        showRight = 1;
    } else {
        showRight = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_RIGHT], showRight);
    if (((u32) (scene->categorySprites[SHOP_ARROW_UP].flags << 0x1C) >> 0x1F) != 0) {
        showUpMark = 1;
    } else {
        showUpMark = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_MARKS], showUpMark);
    if (((u32) (scene->categorySprites[SHOP_ARROW_DOWN].flags << 0x1C) >> 0x1F) != 0) {
        showDownMark = 1;
    } else {
        showDownMark = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_MARKS + 1], showDownMark);
    if (((u32) (scene->categorySprites[SHOP_ARROW_LEFT].flags << 0x1C) >> 0x1F) != 0) {
        showLeftMark = 1;
    } else {
        showLeftMark = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_MARKS + 2], showLeftMark);
    if (((u32) (scene->categorySprites[SHOP_ARROW_RIGHT].flags << 0x1C) >> 0x1F) != 0) {
        showRightMark = 1;
    } else {
        showRightMark = 0;
    }
    SetControlVisibility(&scene->categorySprites[SHOP_ARROW_MARKS + 3], showRightMark);
    SetEntryAnimation(&scene->categorySprites[SHOP_ARROW_MARKS], gShopBooth & 1, 0);
    SetEntryAnimation(&scene->categorySprites[SHOP_ARROW_MARKS + 1], gShopBooth & 1, 0);
    SetEntryAnimation(&scene->categorySprites[SHOP_ARROW_MARKS + 2], ((s32) gShopBooth >> 1) & 1, 0);
    SetEntryAnimation(&scene->categorySprites[SHOP_ARROW_MARKS + 3], ((s32) gShopBooth >> 1) & 1, 0);
    arrow = SHOP_ARROW_UP;
    do {
        /* Integer arithmetic on the address, as the matched code was compiled. */
        SetEntryAnimation((void *) ((arrow * 0x170) + (s32) scene->categorySprites), 0, 0);
        arrow += 1;
    } while (arrow <= SHOP_ARROW_RIGHT);
}

/* qsort comparison of two ranked entries: higher value first, then lower
 * group * 100 + index first. */
s32 CompareScoreRecords(ShopRankEntry *a, ShopRankEntry *b) {
    s32 orderA;
    s32 orderB;
    u16 valueA;
    u16 valueB;

    orderA = (a->group * 0x64) + a->index;
    orderB = (b->group * 0x64) + b->index;
    valueA = a->value;
    valueB = b->value;
    if ((u32) valueA < (u32) valueB) {
        return 1;
    }
    if ((u32) valueA > (u32) valueB) {
        return -1;
    }
    if (orderA < orderB) {
        return -1;
    }
    if (orderA > orderB) {
        return 1;
    }
    return 0;
}
