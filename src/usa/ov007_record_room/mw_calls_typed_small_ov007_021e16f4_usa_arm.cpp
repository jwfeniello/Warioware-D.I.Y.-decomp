/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRecordEntry ov007_021e16f4_usa_call
#define RepeatRecordListScrollUp ov007_021e17e4_usa_call
#define RepeatRecordListScrollDown ov007_021e1984_usa_call
#define ExitRecordRoom ov007_021e264c_usa_call
#define StopRecordVoices ov007_021e2bb4_usa_call
#define PlaySoundEffect target_02005ba4
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define gSound target_020ca010
#define StopStreamEffect target_020061c8
#define ReturnToPreviousScene target_020022b0
/* NAMES END */
#include "wwdiy/record_player.h"

extern "C" {
extern unsigned char gSound[];
void PlaySoundEffect(void *, int);
void StopStreamEffect(void *player);
void ReturnToPreviousScene(void *manager);
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames);
void target_021e2bb4(RecordPlayer *);
}

#define FIRST_TRACK_PLAYER 11  /* sequence player of a song's track 0 */
#define TRACK_PLAYERS 4
#define DRUM_PLAYER 15

/* Copies one 8-byte list entry. The volatile accesses keep the retail
 * code's order: load, store, load, store. */
extern "C" void CopyRecordEntry(RecordEntry *to, const RecordEntry *from) {
  volatile int *out = (volatile int *)to;
  const volatile int *in = (const volatile int *)from;
  out[0] = in[0];
  out[1] = in[1];
}

/* While the list's up arrow is held: once the repeat delay runs out,
 * scrolls the record list up one row and starts the delay again. */
extern "C" void RepeatRecordListScrollUp(RecordPlayer *player) {
  if (--player->repeatDelay < 0) {
    int oldTarget = player->scrollTarget;
    player->scrollTarget = oldTarget - RECORD_ROW_HEIGHT;
    if (player->scrollTarget < 0)
      player->scrollTarget = 0;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
    player->repeatDelay = RECORD_SCROLL_FRAMES;
    if (oldTarget != player->scrollTarget)
      PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  }
}

/* The same for the down arrow, as far as the end of the list. */
extern "C" void RepeatRecordListScrollDown(RecordPlayer *player) {
  if (--player->repeatDelay < 0) {
    int oldTarget = player->scrollTarget;
    player->scrollTarget = oldTarget + RECORD_ROW_HEIGHT;
    if (player->scrollTarget > player->scrollMax)
      player->scrollTarget = player->scrollMax;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
    player->repeatDelay = RECORD_SCROLL_FRAMES;
    if (oldTarget != player->scrollTarget)
      PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  }
}

/* Leaves the record room: stops the record and goes back to the scene the
 * player came from. */
extern "C" void ExitRecordRoom(RecordPlayer *player) {
  target_021e2bb4(player);  /* StopRecordVoices below, by its link name */
  StopStreamEffect(gSound);
  ReturnToPreviousScene(player->base.manager);
}

/* Silences the record at once: the sequence players of its four tracks
 * and of its drums. */
extern "C" void StopRecordVoices(RecordPlayer *) {
  for (int track = 0; track < TRACK_PLAYERS; ++track)
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, 0);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, 0);
}
