/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSelectedSoundSlot ov018_021dfb44_usa_cache_types
#define gNoteEditorCallbacks target_02207820
#define ShowInstrumentGroup target_021dff6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoteEditorCallbacks[]; /* member-function table */
void ShowInstrumentGroup(MusicInstrumentPicker *, MusicWidget *);

/* Shows the group of instrument8275 (switching to its tab, widgets458[6 -
 * group]) and gives `widget` the handler at table entry 83 as its
 * callbackA4. */
void AnimateSelectedSoundSlot(MusicInstrumentPicker *picker, MusicWidget *widget)
{
  ShowInstrumentGroup(picker, &picker->widgets458[6 - ((unsigned)picker->instrument8275 >> 3)]);
  widget->callbackA4 = gNoteEditorCallbacks[83];
}
