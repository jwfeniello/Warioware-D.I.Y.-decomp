#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "Friend Settings". */
void SelectFriendSettingsCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_FRIENDS;
    HighlightWfcCard(scene, card);
    return;
}
