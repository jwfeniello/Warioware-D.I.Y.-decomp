/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleInstrumentGroupTab ov018_021df470_usa_member_update
#define ShowInstrumentGroup target_021dff6c
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
struct Owner {};
extern "C" void PlaySoundEffect(void *, int), ShowInstrumentGroup(void *, void *);
typedef void (Owner::*GroupCallback)(void *);

#define SOUND_GROUP_TAB 7

/* Handles a press on a group tab: unless the tab's group (its value) is
 * already shown, plays sound effect 7, calls the owner's onGroupSelect and
 * switches to the group (ShowInstrumentGroup). */
extern "C" void HandleInstrumentGroupTab(MusicInstrumentPicker *picker, MusicWidget *tab) {
  if (((unsigned)picker->instrument >> 3) == tab->value)
    return;
  PlaySoundEffect(&picker->base.sound, SOUND_GROUP_TAB);
  if ((*(GroupCallback *)&picker->onGroupSelect) && ((Owner *)picker->base.owner))
    (((Owner *)picker->base.owner)->*(*(GroupCallback *)&picker->onGroupSelect))(tab);
  ShowInstrumentGroup(picker, tab);
}
