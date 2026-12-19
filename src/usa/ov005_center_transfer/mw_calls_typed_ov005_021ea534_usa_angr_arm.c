/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFriendSettingsCard ov005_021ea534_usa_angr
#define HighlightWfcCard target_021ea6ac
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "Friend Settings". */
void SelectFriendSettingsCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_FRIENDS;
    HighlightWfcCard(scene, card);
    return;
}
