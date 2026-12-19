/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseScreenTilemaps ov005_021deb3c_usa_call
#define HideStoreSprites ov005_021f46a4_usa_call
#define ShowWindowText ov005_021fcb2c_usa_call
#define SetControlVisibility target_0200ea20
#define SizePromptToText target_020388fc
#define ReleaseTilemapCells target_02008dec
#define ResetBackgroundLayers target_02009b20
#define PlaceWindowFigure target_021fcbcc
/* NAMES END */
#include "wwdiy/center.h"

void ReleaseTilemapCells(BgLayer *layer);
void ResetBackgroundLayers(BgLayer *layers);
void SetControlVisibility(void *control, int visible);
void SizePromptToText(CenterScene *scene, BgLayer *frame, const char *text, int firstTile, int unknown,
                     int openSound, int closeSound, int buttonRise);
void PlaceWindowFigure(CenterScene *scene, MenuSprite *sprite);

/* Frees the tilemaps of all eight BG layers and gives them their start
 * values. */
void ReleaseScreenTilemaps(void)
{
    int i;

    for (i = 0; i < 8; i++)
        ReleaseTilemapCells(&gBgLayers[i]);
    ResetBackgroundLayers(gBgLayers);
}

/* Hides every sprite of the NinSoft Store. */
void HideStoreSprites(CenterScene *scene)
{
    int i;

    SetControlVisibility(&scene->storeList, 0);
    SetControlVisibility(&scene->storeDigitList, 0);
    SetControlVisibility(&scene->enteredStamp, 0);
    SetControlVisibility(&scene->storeRowList, 0);
    SetControlVisibility(&scene->storeCountList, 0);
    SetControlVisibility(&scene->bioList, 0);
    for (i = 0; i < CENTER_STORE_SPRITES; i++)
        SetControlVisibility(&scene->storeSprites[i], 0);
}

/* First tile of a prompt's text on its BG. */
#define PROMPT_FIRST_TILE 0x100

/* Sizes a prompt window to `text`, with `frame` as its border. With a
 * `figure` (the carriers shown in the window) there is room below the text
 * and the figure is placed there. */
void ShowWindowText(CenterScene *scene, const char *text, MenuSprite *figure, BgLayer *frame)
{
    if (figure != 0)
        SizePromptToText(scene, frame, text, PROMPT_FIRST_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND,
                        PROMPT_BUTTON_RISE);
    else
        SizePromptToText(scene, frame, text, PROMPT_FIRST_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 0);
    scene->dimmed = 0;
    SetControlVisibility(&scene->control28548, 1);
    if (figure != 0)
        PlaceWindowFigure(scene, figure);
}
