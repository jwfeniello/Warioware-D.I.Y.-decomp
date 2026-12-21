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
