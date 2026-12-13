/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPreviewPlayback ov013_021e06a0_usa_ResetPreviewPlayback
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define InitTempoTiming target_020346e8
#define PositionArrangementTimelineMarkers target_021e1d4c
#define ShowRecordPlaybackTime target_021e1e60
#define UpdateAnimationTimer target_0200d814
#define SetEntryAnimation target_02011960
#define HideBgLayers_021e1984 target_021e1984
#define gEditLock target_021a2c24
#define RestartControlAnimation target_0200f274
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[], target_020ca010[];
extern SaveManagerHigh gSaveManagerHigh;
extern int gEditLock;
extern SceneCallback gRecordHomeHandlers[];
void InitTempoTiming(MusicTiming *, int), PositionArrangementTimelineMarkers(RecordHome *),
    ShowRecordPlaybackTime(RecordHome *),
    UpdateAnimationTimer(u8 *), SetSpriteAnimationIndex(u8 *, short),
    SetEntryAnimation(RecordHomeSprite *, int, int), HideBgLayers_021e1984(RecordHome *),
    RestartControlAnimation(u8 *, int), ResetMenuSoundState(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int);
}

/* The rewind button (bars[HOME_BAR_REWIND]; also called with no button
 * before the quit prompts): stops the song, puts the playhead and the time
 * back to the start, shows the stopped playhead and the play button, whose
 * next press plays (HOME_HANDLER_PLAY_37). */
extern "C" void ResetPreviewPlayback(RecordHome *home, RecordHomeSprite *button) {
  if (button)
    ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  target_0219f010[HOME_SYSTEM_BUSY] = 0;
  home->playing = 0;
  InitTempoTiming(&home->timing, 0);
  PositionArrangementTimelineMarkers(home);
  ShowRecordPlaybackTime(home);
  UpdateAnimationTimer(home->topSprites[HOME_TOP_PLAYHEAD].motion);
  if (HOME_UBYTE(((RecordFile *)gSaveManagerHigh.writeRecord)->song.option))
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_OPTION_STOPPED);
  else
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_STOPPED);
  SetEntryAnimation(&home->bars[HOME_BAR_PLAY], 0, 0);
  SceneCallback onPress = gRecordHomeHandlers[HOME_HANDLER_PLAY_37];
  onPress.adjust -= SCENE_CALLBACK_ADJUST;
  home->bars[HOME_BAR_PLAY].press = onPress;
  HideBgLayers_021e1984(home);
}
