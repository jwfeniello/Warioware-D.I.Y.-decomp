/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSoundTrackSelection ov018_021dfb8c_usa_PositionSoundTrackSelection
#define gNoteEditorCallbacks target_02207820
#define SelectTrackInstrument target_021defe8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicCallback gNoteEditorCallbacks[]; /* member-function table */
void SelectTrackInstrument(MusicInstrumentPicker *, MusicWidget *);
}

/* Chooses the button of instrument8275 on the page of the track
 * (SelectTrackInstrument) and gives `widget` a callbackA4 from the table:
 * entry 82 for a melodic track, 38 for the rhythm track. */
extern "C" void PositionSoundTrackSelection(MusicInstrumentPicker *picker, MusicWidget *widget) {
  int function, adjust;
  if (picker->track != MUSIC_RHYTHM_TRACK) {
    SelectTrackInstrument(picker, &picker->widgets458[picker->instrument8275 % 8 + 10]);
    function = gNoteEditorCallbacks[82].word[0];
    adjust = gNoteEditorCallbacks[82].word[1];
  } else {
    SelectTrackInstrument(picker, &picker->widgets3EB0[picker->instrument8275 % 8 + 1]);
    function = gNoteEditorCallbacks[38].word[0];
    adjust = gNoteEditorCallbacks[38].word[1];
  }
  widget->callbackA4.word[0] = function;
  widget->callbackA4.word[1] = adjust;
}
