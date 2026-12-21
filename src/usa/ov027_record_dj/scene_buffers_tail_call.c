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
