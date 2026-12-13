/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallDestroySceneBuffers ov027_021decc8_usa_m2c
#define TailCallLocalFunc_021decd4 ov027_021decd4_usa_m2c
#define SetUpRecordDj target_021dece0
#define DestroySceneBuffers target_021df880
/* NAMES END */
#include "wwdiy/record_dj.h"

/* SetUpRecordDj is func_ov027_021dece0, the screen's setup (not
 * matched). */
void SetUpRecordDj(RecordDj *dj);
void DestroySceneBuffers(RecordDj *dj);

/* A virtual method of the scene: frees its resources (DestroySceneBuffers). */
void CallDestroySceneBuffers(RecordDj *dj) {
    DestroySceneBuffers(dj);
}

/* A virtual method of the scene: runs the setup (func_ov027_021dece0),
 * which loads the graphics, builds the widgets and resets the playback. */
void TailCallLocalFunc_021decd4(RecordDj *dj) {
    SetUpRecordDj(dj);
}
