/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGamesTab ov005_021e65dc_usa_m2c
#define SelectRecordsTab ov005_021e65ec_usa_m2c
#define ReturnToBoxChoiceStep ov005_021e6284_usa_m2c
#define ReturnAfterLossStep ov005_021e6294_usa_m2c
#define WatchPartnerAtBoxChoice ov005_021e59a8_usa_m2c
#define ChooseSendBox ov005_021e5d18_usa_m2c
#define ChooseCatalogBox ov005_021e5d28_usa_m2c
#define SetSendingBox target_021e5cbc
#define ReturnToBoxChoice target_021e6204
#define ChangeShelfTab target_021e660c
#define HandlePartnerCommand target_021e69ec
#define IsScreenShown target_0220286c
#define ReadPartnerCommand target_021e5a34
#define IsWindowOpen target_02202b54
#define PressPromptChoiceSecond target_020360ac
/* NAMES END */
#include "wwdiy/center_calls.h"
 SetSendingBox();
 ReturnToBoxChoice();
 ChangeShelfTab();
 HandlePartnerCommand();

/* The tabs "Games" and "Records" of an exchange shelf ("Comics" is
 * SelectComicsTab). */

void SelectGamesTab(CenterScene *scene, MenuSprite *tab) {
    ChangeShelfTab(scene, tab, SAVE_KIND_GAME);
}

/* The tab "Records". */
void SelectRecordsTab(CenterScene *scene, MenuSprite *tab) {
    ChangeShelfTab(scene, tab, SAVE_KIND_RECORD);
}

/* The scene control's step while the shelf closes: after "Back", and after
 * a lost connection. */

void ReturnToBoxChoiceStep(CenterScene *scene) {
    ReturnToBoxChoice(scene, 0);
}

/* The same after a lost connection. */
void ReturnAfterLossStep(CenterScene *scene) {
    ReturnToBoxChoice(scene, 1);
}

/* Step of the box choice: waits for the partner's command. If "End
 * connection?" is open then, it is answered "No" after 60 frames. */
void WatchPartnerAtBoxChoice(CenterScene *scene) {
    unsigned char command;

    if (IsScreenShown(scene) == 0) {
        return;
    }
    if (MENU_CONTROL_BITS(&scene->base.promptList)->visible != 0) {
        command = ReadPartnerCommand(scene->link, 0);
        if (IsWindowOpen(scene) == 0) {
            return;
        }
        if ((unsigned int) (command - CENTER_LINK_SEND) > CENTER_LINK_REQUEST - CENTER_LINK_SEND) {
            return;
        }
        if (scene->timer < 60) {
            return;
        }
        PressPromptChoiceSecond(scene);
        scene->root.flags |= SCENE_CONTROL_LOCKED;
        return;
    }
    HandlePartnerCommand(scene);
}

/* The box "Send" and the catalog "View" touched. */

void ChooseSendBox(CenterScene *scene, MenuSprite *box) {
    SetSendingBox(scene, box, 1U);
}

/* The catalog "View": to ask for one of the partner's products. */
void ChooseCatalogBox(CenterScene *scene, MenuSprite *catalog) {
    SetSendingBox(scene, catalog, 0U);
}
