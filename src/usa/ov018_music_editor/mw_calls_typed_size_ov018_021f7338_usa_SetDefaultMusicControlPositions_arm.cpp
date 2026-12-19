/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetArrangementPickerCursors ov018_021f7338_usa_SetDefaultMusicControlPositions
#define MoveDisplayObjectTo target_0200f084
#define gTrackPickerLayout target_0220b29c
#define ResetArrangementPickerCursors_data_0220b39c target_0220b39c
#define gVolumePickerLayout target_0220ae9c
#define gPanPickerLayout target_0220b09c
/* NAMES END */
#include "wwdiy/music_editor.h"
extern "C" {
/* Layout records (ArrangementLayout format) of the picker panel's track
 * selector (trackPicker), its widget 12, the volume picker and the pan
 * picker. */
extern const ArrangementLayout gTrackPickerLayout[], ResetArrangementPickerCursors_data_0220b39c[], gVolumePickerLayout[],
    gPanPickerLayout[];
void MoveDisplayObjectTo(MusicWidget *, short, short, int, int);
}

/* Resets the picker panel: pickerTrack 0, pickerKind PICKER_INSTRUMENT,
 * pickerVolume 3 and pickerPan 2, and moves the track cursor
 * (trackPicker[5]), trackPicker[12] and the volume and pan cursors
 * (volumePicker[5], panPicker[5]) to their layout positions. */
extern "C" void ResetArrangementPickerCursors(ArrangementScene *scene) {
  scene->pickerTrack = 0;
  scene->pickerKind = PICKER_INSTRUMENT;
  MoveDisplayObjectTo(&scene->trackPicker[5], gTrackPickerLayout[0].x,
                                  gTrackPickerLayout[0].y, 0, 4);
  MoveDisplayObjectTo(&scene->trackPicker[12], ResetArrangementPickerCursors_data_0220b39c[2].x,
                                  ResetArrangementPickerCursors_data_0220b39c[2].y, 0, 4);
  scene->pickerVolume = 3;
  MoveDisplayObjectTo(&scene->volumePicker[5], gVolumePickerLayout[scene->pickerVolume].x,
                                  gVolumePickerLayout[scene->pickerVolume].y, 0, 4);
  scene->pickerPan = 2;
  MoveDisplayObjectTo(&scene->panPicker[5], gPanPickerLayout[scene->pickerPan].x,
                                  gPanPickerLayout[scene->pickerPan].y, 0, 4);
}
