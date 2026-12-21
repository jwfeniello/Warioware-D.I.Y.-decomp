typedef int s32;
#include "wwdiy/record_dj.h"

void StartSceneBase(RecordDj *dj);
void SetUpRecordDj(RecordDj *dj); /* func_ov027_021dece0, the setup (not matched) */
void NNS_SndHeapLoadState(s32 heap, s32 level);
/* target_0208dea0(group, heap): probably NNS_SndArcLoadGroup; the name looks wrong. */
void target_0208dea0(s32 group, s32 heap);
/* data_0219f040, probably the sound heap. */
extern s32 target_0219f040;

/* A virtual method of the scene, probably its start: sets up the scene
 * base's prompt controls and the screen (func_ov027_021dece0), then puts
 * the sound heap back to its state 2 and loads sound group 37 into it
 * (probably the pads' sounds). */
void StartRecordDj(RecordDj *dj) {
    StartSceneBase(dj);
    SetUpRecordDj(dj);
    NNS_SndHeapLoadState(target_0219f040, 2);
    target_0208dea0(RECORD_DJ_SOUND_GROUP, target_0219f040);
}
