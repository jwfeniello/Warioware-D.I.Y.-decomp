#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[], gSound[];
extern SaveManagerHigh gSaveManagerHigh;
extern int gEditLock;
extern SceneCallback gRecordHomeHandlers[];
void InitTempoTiming(MusicTiming *, int), PositionArrangementTimelineMarkers(RecordHome *),
    ShowRecordPlaybackTime(RecordHome *),
    ClearMotion(u8 *), SetSpriteAnimationIndex(u8 *, short),
    SetEntryAnimation(RecordHomeSprite *, int, int), StopRecordPreviewVoices(RecordHome *),
    StartMotionDelay(u8 *, int), StopMusic(u8 *, int),
    StartDisplayFade(u8 *, int, int, int, int);
}

/* The rewind button (bars[HOME_BAR_REWIND]; also called with no button
 * before the quit prompts): stops the song, puts the playhead and the time
 * back to the start, shows the stopped playhead and the play button, whose
 * next press plays (HOME_HANDLER_PLAY_37). */
extern "C" void ResetPreviewPlayback(RecordHome *home, RecordHomeSprite *button) {
  if (button)
    ShowButtonStateAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  target_0219f010[HOME_SYSTEM_BUSY] = 0;
  home->playing = 0;
  InitTempoTiming(&home->timing, 0);
  PositionArrangementTimelineMarkers(home);
  ShowRecordPlaybackTime(home);
  ClearMotion(home->topSprites[HOME_TOP_PLAYHEAD].motion);
  if (HOME_UBYTE(((RecordFile *)gSaveManagerHigh.writeRecord)->song.option))
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_OPTION_STOPPED);
  else
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_STOPPED);
  SetEntryAnimation(&home->bars[HOME_BAR_PLAY], 0, 0);
  SceneCallback onPress = gRecordHomeHandlers[HOME_HANDLER_PLAY_37];
  onPress.adjust -= SCENE_CALLBACK_ADJUST;
  home->bars[HOME_BAR_PLAY].press = onPress;
  StopRecordPreviewVoices(home);
}
