/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define ShowComicHomeTab target_021e18a8
#define ChooseComicPanel target_021e1c78
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;

void SetControlVisibility(void *control, s32 visible);
void MoveSpriteToObjectPos(MenuSprite *sprite, MenuSprite *target, s32 frames, s32 easing);
void ShowComicHomeTab(ComicHome *home);
void ChooseComicPanel(ComicHome *home, s32 panel);
extern s32 gComicSelectedPanel;

/* Ends copying (COMIC_CB_END_COPY, after Paste or Cancel; proposed
 * EndComicPanelCopy): puts the thumbnails back to palette 0 and unlocks
 * them, chooses the panel that was copied again, unlocks the scene's
 * control and the tabs, shows the used panel's buttons instead of the copy
 * buttons and refreshes the tab. */
void ov014_021e09d8_usa_m2c_sweep_sp2p4_byte_s(ComicHome *home) {
    MenuSprite *thumbnails = home->panelSprites;
    s32 panel = 0;
    do {
        MenuSprite *thumbnail = &thumbnails[panel];
        panel += 1;
        thumbnail->attributes &= ~0xF000; /* palette 0 */
        thumbnail->flags &= ~SCENE_CONTROL_LOCKED;
    } while (panel < COMIC_HOME_PANELS);
    gComicSelectedPanel = home->copySource;
    home->copySource = -1;
    home->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    MoveSpriteToObjectPos(&home->panelSprites[COMIC_CURSOR], &thumbnails[gComicSelectedPanel], 8, 4);
    home->tabGroup.flags &= ~SCENE_CONTROL_LOCKED;
    SetControlVisibility(&home->panelButtonList, 1);
    SetControlVisibility(&home->copyList, 0);
    ShowComicHomeTab(home);
    ChooseComicPanel(home, gComicSelectedPanel);
}
