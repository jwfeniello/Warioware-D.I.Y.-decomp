/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetArrangementPickerCursors ov018_021f7338_usa_SetDefaultMusicControlPositions
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "wwdiy/music_editor.h"
extern "C" {
/* Layout records (ArrangementLayout format) of the picker panel's track
 * selector (trackPicker), its widget 12, the volume picker and the pan
 * picker. */
extern const ArrangementLayout target_0220b29c[], target_0220b39c[], target_0220ae9c[],
    target_0220b09c[];
void MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, int, int);
}

/* Resets the picker panel: pickerTrack 0, pickerKind PICKER_INSTRUMENT,
 * pickerVolume 3 and pickerPan 2, and moves the track cursor
 * (trackPicker[5]), trackPicker[12] and the volume and pan cursors
 * (volumePicker[5], panPicker[5]) to their layout positions. */
extern "C" void ResetArrangementPickerCursors(ArrangementScene *scene) {
  scene->pickerTrack = 0;
  scene->pickerKind = PICKER_INSTRUMENT;
  MoveWidgetToAbsolutePositionAlt(&scene->trackPicker[5], target_0220b29c[0].x,
                                  target_0220b29c[0].y, 0, 4);
  MoveWidgetToAbsolutePositionAlt(&scene->trackPicker[12], target_0220b39c[2].x,
                                  target_0220b39c[2].y, 0, 4);
  scene->pickerVolume = 3;
  MoveWidgetToAbsolutePositionAlt(&scene->volumePicker[5], target_0220ae9c[scene->pickerVolume].x,
                                  target_0220ae9c[scene->pickerVolume].y, 0, 4);
  scene->pickerPan = 2;
  MoveWidgetToAbsolutePositionAlt(&scene->panPicker[5], target_0220b09c[scene->pickerPan].x,
                                  target_0220b09c[scene->pickerPan].y, 0, 4);
}
