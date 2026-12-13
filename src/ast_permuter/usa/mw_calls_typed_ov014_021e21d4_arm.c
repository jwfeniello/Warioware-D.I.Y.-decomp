/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRecordTabControls_021e21d4 ov014_021e21d4_usa_ast
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gEditLock target_021a2c24
#define IsRecordTabAvailable target_021e25fc
#define IsSceneModeFlagSet_021e2648 target_021e2648
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SetControlVisibility();
M2C_UNK SetEntryAnimation();
extern s32 gComicHomeTab;
extern s32 gEditLock;
extern s32 gComicSelectedPanel;
s32 IsRecordTabAvailable();
s32 IsSceneModeFlagSet_021e2648();

/* Hides the buttons that can't be used (proposed HideLockedComicButtons):
 * while read-only the Save, View and Ship buttons. On the panels tab, for a
 * locked panel everything but Edit, which shows the locked animation; on
 * the title tab, Edit while the title is locked. */
void RefreshRecordTabControls_021e21d4(ComicHome *home) {
    if (gEditLock == COMIC_EDIT_READ_ONLY) {
        SetControlVisibility(&home->menuButtons[COMIC_BUTTON_SAVE], 0);
        SetControlVisibility(&home->menuButtons[COMIC_BUTTON_VIEW], 0);
        SetControlVisibility(&home->menuButtons[COMIC_BUTTON_SHIP], 0);
    }
    switch (gComicHomeTab) {
    case COMIC_TAB_PANELS:
        if (IsRecordTabAvailable(home, gComicSelectedPanel) != 0) {
            SetControlVisibility(&home->emptyButtons[COMIC_BUTTON_DRAW], 0);
            SetControlVisibility(&home->emptyButtons[COMIC_BUTTON_IMPORT], 0);
            SetControlVisibility(&home->panelButtons[COMIC_BUTTON_COPY], 0);
            SetControlVisibility(&home->panelButtons[COMIC_BUTTON_DELETE], 0);
            SetControlVisibility(&home->panelButtons[COMIC_BUTTON_EDIT], 1);
            SetEntryAnimation(&home->panelButtons[COMIC_BUTTON_EDIT], 0, COMIC_EDIT_LOCKED_ANIMATION);
            return;
        }
        SetControlVisibility(&home->panelButtons[COMIC_BUTTON_EDIT], 1);
        SetEntryAnimation(&home->panelButtons[COMIC_BUTTON_EDIT], 0, 0);
        return;
    case COMIC_TAB_TITLE:
        if (IsSceneModeFlagSet_021e2648(home) != 0) {
            SetControlVisibility(&home->panelButtons[COMIC_BUTTON_EDIT], 0);
            return;
        }
        SetControlVisibility(&home->panelButtons[COMIC_BUTTON_EDIT], 1);
        SetEntryAnimation(&home->panelButtons[COMIC_BUTTON_EDIT], 0, 0);
        return;
    }
}
