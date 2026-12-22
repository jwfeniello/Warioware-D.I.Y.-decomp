#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

typedef unsigned int u32;

extern u8 target_021a2b75[];
extern MusicSong *gMusicSong;
/* The record the music editor edits (docs/music_editor.md). */
extern RecordFile *target_021a2c20;
extern SaveManagerHigh gSaveManagerHigh;

/* The Make button after the fade (HOME_HANDLER_OPEN_EDITOR): rewinds the
 * timing and calls the music editor (scene mode 17) on the record's song,
 * keeping this screen on the scene stack; clears the flag at
 * data_021a2b75. */
void  OpenRecordInMusicEditor(RecordHome *home)
{
  InitTempoTiming(&home->timing, 0);
  RequestSceneMode(home->base.manager, RECORD_HOME_SCENE_MUSIC_EDITOR);
  target_021a2c20 = (RecordFile *)gSaveManagerHigh.writeRecord;
  gMusicSong = &((RecordFile *)gSaveManagerHigh.writeRecord)->song;
  (*(u8 *)target_021a2b75) = 0;
}
