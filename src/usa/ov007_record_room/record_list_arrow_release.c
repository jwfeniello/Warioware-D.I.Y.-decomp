typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

extern SceneCallback gNoCallback;
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);

/* Release (and slide-off) handler of the list's up arrow: ends the repeated
 * scrolling by clearing the arrow's release, leave and step callbacks. */
void ReleaseRecordListUpArrow(RecordPlayer *player, RecordSprite *button) {
    ShowButtonStateAndPlaySound(player, button, 0U, 0, 0);
    button->release = gNoCallback;
    button->leave = gNoCallback;
    button->step = gNoCallback;
}

/* The same for the down arrow. */
void ReleaseRecordListDownArrow(RecordPlayer *player, RecordSprite *button) {
    ShowButtonStateAndPlaySound(player, button, 0U, 0, 0);
    button->release = gNoCallback;
    button->leave = gNoCallback;
    button->step = gNoCallback;
}
