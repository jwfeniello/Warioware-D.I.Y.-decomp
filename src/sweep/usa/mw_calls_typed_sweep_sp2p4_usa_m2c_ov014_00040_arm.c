/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateComicGuidePose ov014_021e1ad0_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define DrawSpriteText_0203779c target_0203779c
#define HideLockedComicButtons target_021e21d4
#define gSaveManagerHigh target_021cad24
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define DrawSpriteText_0203753c target_0203753c
#define gEditLock target_021a2c24
#define IsComicPanelUsed target_021e2330
#define CountFreeComicPanels target_021e25a4
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

void SetControlVisibility(void *control, s32 visible);
void SetAnimationActive(void *sprite, s32 active);
void MoveControlToControl(MenuSprite *sprite, MenuSprite *target);
void DrawSpriteText_0203753c(MenuSprite *sprite, unsigned char *text);
void DrawSpriteText_0203779c(MenuSprite *sprite, unsigned char *text, unsigned char *font, s32, s32, s32);
/* ov014_021e1b2c_usa_m2c_sweep_sp2p4_byte below, called by its retail address (this file's
 * copy has a link name of its own). */
void target_021e1b2c(ComicHome *home);
void HideLockedComicButtons(ComicHome *home);
extern M2C_UNK gSaveManagerHigh;
extern s32 gComicHomeTab;
extern s32 gComicGuidePose;
extern s32 gEditLock;
extern s32 gComicSelectedPanel;
s32 IsComicPanelUsed(ComicHome *home, ComicData *comic, s32 panel);
s32 CountFreeComicPanels(ComicHome *home);

/* The title sprite's text layout (DrawSpriteText_0203779c). */
#define TITLE_TEXT_ARGS 0x12, 2, 3

/* Shows the controls of the tab shown (proposed ShowComicTabControls): the
 * panels with the cursor on the chosen one, or the title; the import
 * picker is hidden. Then refreshes the buttons. */
void ov014_021e1a10_usa_m2c_sweep_sp2p4_byte(ComicHome *home) {
    switch (gComicHomeTab) {
    case COMIC_TAB_PANELS:
        SetControlVisibility(&home->panelList, 1);
        MoveControlToControl(&home->panelSprites[COMIC_CURSOR], &home->panelSprites[gComicSelectedPanel]);
        SetControlVisibility(&home->titleList, 0);
        SetControlVisibility(&home->importList, 0);
        break;
    case COMIC_TAB_TITLE:
        SetControlVisibility(&home->panelList, 0);
        SetControlVisibility(&home->titleList, 1);
        SetControlVisibility(&home->importList, 0);
        break;
    }
    target_021e1b2c(home);
}

/* Sets the guide's pose for the tab (proposed UpdateGuidePose); when it
 * changes, the guide's animation stops until it is shown again. */
void UpdateComicGuidePose(ComicHome *home) {
    s32 pose;

    pose = gComicGuidePose;
    switch (gComicHomeTab) {
    case COMIC_TAB_TITLE:
        pose = COMIC_GUIDE_TITLE;
        break;
    case COMIC_TAB_PANELS:
        pose = COMIC_GUIDE_PANELS;
        break;
    }
    if (gComicGuidePose == pose) {
        return;
    }
    gComicGuidePose = pose;
    SetAnimationActive(&home->guide, 0);
}

/* Shows the buttons for the tab and the chosen panel (proposed
 * RefreshComicPanelButtons). Panels tab: Draw and Import for an unused
 * panel, otherwise Edit, Copy (while there is an unlocked unused panel to
 * copy to) and Delete (unless read-only). Title tab: the Edit button
 * alone. The copy buttons are hidden. HideLockedComicButtons
 * then hides what is locked. */
void ov014_021e1b2c_usa_m2c_sweep_sp2p4_byte(ComicHome *home) {
    s32 empty;
    s32 used;
    s32 canDelete;
    s32 canCopy;

    switch (gComicHomeTab) {
    case COMIC_TAB_PANELS:
        if (IsComicPanelUsed(home, *(ComicData **)((u8 *)&gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD), gComicSelectedPanel) == 0) {
            empty = 1;
        } else {
            empty = 0;
        }
        SetControlVisibility(&home->emptyList, empty);
        if (empty == 0) {
            used = 1;
        } else {
            used = 0;
        }
        SetControlVisibility(&home->panelButtonList, used);
        SetControlVisibility(&home->emptyButtons[COMIC_BUTTON_DRAW], empty);
        SetControlVisibility(&home->emptyButtons[COMIC_BUTTON_IMPORT], empty);
        if (gEditLock != COMIC_EDIT_READ_ONLY) {
            canDelete = 1;
        } else {
            canDelete = 0;
        }
        SetControlVisibility(&home->panelButtons[COMIC_BUTTON_DELETE], canDelete);
        if (CountFreeComicPanels(home) > 0) {
            canCopy = 1;
        } else {
            canCopy = 0;
        }
        SetControlVisibility(&home->panelButtons[COMIC_BUTTON_COPY], canCopy);
        SetControlVisibility(&home->copyList, 0);
        break;
    case COMIC_TAB_TITLE:
        SetControlVisibility(&home->emptyList, 0);
        SetControlVisibility(&home->panelButtonList, 1);
        SetControlVisibility(&home->panelButtons[COMIC_BUTTON_DELETE], 0);
        SetControlVisibility(&home->panelButtons[COMIC_BUTTON_COPY], 0);
        SetControlVisibility(&home->copyList, 0);
        break;
    }
    HideLockedComicButtons(home);
}

/* Draws the shown comic's title into the title tab's sprite and the
 * header bar (proposed DrawComicTitle), after ending it at
 * COMIC_HOME_TITLE_END. */
void ov014_021e1dd8_usa_m2c_sweep_sp2p4_byte(ComicHome *home) {
    ComicData *comic;

    comic = *(ComicData **)((u8 *)&gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD);
    comic->titleEnd = 0;
    DrawSpriteText_0203779c(&home->titleSprites[COMIC_TITLE_SPRITE], comic->title, gFont, TITLE_TEXT_ARGS);
    DrawSpriteText_0203753c(&home->headerSprites[COMIC_HEADER_TITLE], comic->title);
}
