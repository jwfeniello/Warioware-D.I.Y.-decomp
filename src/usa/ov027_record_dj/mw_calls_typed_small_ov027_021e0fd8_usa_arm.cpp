/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopRecordDjVoices ov027_021e0fd8_usa_call
#define ExitRecordDj ov027_021e100c_usa_call
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define gSound target_020ca010
#define StopStreamEffect target_020061c8
#define ReturnToPreviousScene target_020022b0
/* NAMES END */
#include "wwdiy/record_dj.h"

extern "C" {
extern unsigned char gSound[];
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames);
void target_021e0fd8(RecordDj *);
void StopStreamEffect(void *player);
void ReturnToPreviousScene(void *manager);
}

#define FIRST_TRACK_PLAYER 11  /* sequence player of the record's track 0 */
#define TRACK_PLAYERS 4
#define DRUM_PLAYER 15

/* Silences the record at once: the sequence players of its four tracks
 * and of its drums. */
extern "C" void StopRecordDjVoices(RecordDj *) {
  for (int track = 0; track < TRACK_PLAYERS; ++track)
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, 0);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, 0);
}

/* Leaves the screen: stops the record and goes back to the scene the
 * player came from. */
extern "C" void ExitRecordDj(RecordDj *dj) {
  target_021e0fd8(dj);  /* StopRecordDjVoices above, by its link name */
  StopStreamEffect(gSound);
  ReturnToPreviousScene(dj->base.manager);
}
