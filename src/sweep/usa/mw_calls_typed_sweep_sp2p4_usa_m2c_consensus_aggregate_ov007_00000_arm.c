/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRecordListUpArrow ov007_021e1848_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseRecordListDownArrow ov007_021e19ec_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

extern SceneCallback gNoCallback;
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* Release (and slide-off) handler of the list's up arrow: ends the repeated
 * scrolling by clearing the arrow's release, leave and step callbacks. */
void ReleaseRecordListUpArrow(RecordPlayer *player, RecordSprite *button) {
    ActivateButtonAndPlaySound(player, button, 0U, 0, 0);
    button->release = gNoCallback;
    button->leave = gNoCallback;
    button->step = gNoCallback;
}

/* The same for the down arrow. */
void ReleaseRecordListDownArrow(RecordPlayer *player, RecordSprite *button) {
    ActivateButtonAndPlaySound(player, button, 0U, 0, 0);
    button->release = gNoCallback;
    button->leave = gNoCallback;
    button->step = gNoCallback;
}
