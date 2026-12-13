/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordPlaybackScene ov007_021def20_usa_virtual_update
#define UpdateRecordPlayback target_021e2670
#define UpdateRecordLevelMeters target_021e3020
#define UpdateRecordList target_021e2c84
#define UpdateRecordPlaybackClock target_021e3468
#define ShowRecordLength target_021e3640
#define AssignVisibleRecordRows target_021e3360
/* NAMES END */
#include "wwdiy/record_player.h"
extern "C" void UpdateRecordPlayback(RecordPlayer *);
extern "C" void UpdateRecordLevelMeters(RecordPlayer *);
extern "C" void UpdateRecordList(RecordPlayer *);
extern "C" void UpdateRecordPlaybackClock(RecordPlayer *);
extern "C" void ShowRecordLength(RecordPlayer *);
extern "C" void AssignVisibleRecordRows(RecordPlayer *);
/* The scene's control (SceneBase.control); slot 3 updates it with the
 * frame time. */
struct Component { virtual int entry0(); virtual int entry1(); virtual int entry2(); virtual int update(int); };

/* The scene's update, every frame: plays the record, updates the level
 * meters, the list, the clock and the length digits, counts down the rows'
 * settling after a drop, and updates the control with the frame time (the
 * field RECORD_PLAYER_FRAME_TIME_OFFSET of the virtual base, found through
 * vtable[-3]). */
extern "C" int UpdateRecordPlaybackScene(RecordPlayer *player) {
 player->recordLoaded = 0;
 UpdateRecordPlayback(player);
 UpdateRecordLevelMeters(player);
 UpdateRecordList(player);
 UpdateRecordPlaybackClock(player);
 ShowRecordLength(player);
 int count = player->rowSettleFrames;
 if (count) {
  count--; player->rowSettleFrames = count;
  if (count == 0) {
  for (int i = 0; i < RECORD_PLAYLIST_MAX; i++) player->rowOffsets[i] = 0;
  AssignVisibleRecordRows(player);
  }
 }
 int offset = ((int **)player)[0][-3];
 return ((Component *)&player->base.control)->update(
     *(int *)((unsigned char *)player + offset + RECORD_PLAYER_FRAME_TIME_OFFSET));
}
