/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowThemeDetails ov005_021f3bc8_usa_lost_call_results
#define DrawChallengeTheme target_021f031c
#define gScreens target_020c94f4
#define CopyTilemapRectangle target_0200906c
#define GetStoreThemeNumber target_021f0d7c
#define SetStoreSpritePriorities target_021f3acc
#define gMainBg1 target_021a0ae4
/* NAMES END */
#include "wwdiy/center.h"
/* The BG priorities, probably: BG0 at 0x64 to BG3 at 0x70 */
#define BG_PRIORITY(n) (*(unsigned int *)((unsigned char *)gScreens + 0x64 + (n) * 4))
extern unsigned char gCenterWork[];
extern void CopyTilemapRectangle();
extern void DrawChallengeTheme();
extern unsigned int GetStoreThemeNumber();
extern void SetStoreSpritePriorities();

/* The details window of the theme shelf is open: puts its layer in front and
 * draws the theme's sheet and text (DrawChallengeTheme) in it. */
void  ShowThemeDetails(CenterScene *scene)
{
    int work;
    int theme;
    unsigned int number;

    BG_PRIORITY(2) = 0;
    BG_PRIORITY(1) = 1;
    BG_PRIORITY(0) = 2;
    BG_PRIORITY(3) = 3;
    SetStoreSpritePriorities(scene, 1);
    gScreens[SCREEN_MAIN].bgScroll[2][1] = 0;
    CopyTilemapRectangle(((void *)&gMainBg1), 2, 8, 0x1Cu, 0xEu, &scene->screens[CENTER_SCREEN_NTD_T2], 0, 0);
    work = *(unsigned int *)gCenterWork;
    theme = ((CenterWork *)*(unsigned int *)gCenterWork)->store.theme;
    number = GetStoreThemeNumber((int)scene, theme);
    DrawChallengeTheme(scene, number, (int *)(work + OFFSET_OF(CenterWork, store.themeTexts) + CENTER_THEME_TEXT * theme), 0);
}
