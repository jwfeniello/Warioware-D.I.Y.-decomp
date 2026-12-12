/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPreviewPlayback ov013_021e06a0_usa_ResetPreviewPlayback
#define SetSpriteAnimationIndex target_0200aa2c
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define InitTempoTiming target_020346e8
#define PositionArrangementTimelineMarkers target_021e1d4c
#define SetPreviewPlaybackTimedAnimation target_021e1e60
#define UpdateAnimationTimer target_0200d814
#define SetEntryAnimation target_02011960
#define HideBgLayers_021e1984 target_021e1984
#define RestartControlAnimation target_0200f274
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
extern "C" {
extern u8 target_0219f010[], target_021cad24[], target_020ca010[];
extern int target_021a2c24;
extern CB SceneThunk_CallMember38Virtual08_021e3440[];
void InitTempoTiming(u8 *, int), PositionArrangementTimelineMarkers(u8 *), SetPreviewPlaybackTimedAnimation(u8 *),
    UpdateAnimationTimer(u8 *), SetSpriteAnimationIndex(u8 *, short),
    SetEntryAnimation(u8 *, int, int), HideBgLayers_021e1984(u8 *),
    RestartControlAnimation(u8 *, int), ResetMenuSoundState(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" void ResetPreviewPlayback(u8 *s, u8 *w) {
  if (w)
    ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  target_0219f010[0xd3] = 0;
  s[0x18628] = 0;
  InitTempoTiming(s + 0x1862c, 0);
  PositionArrangementTimelineMarkers(s);
  SetPreviewPlaybackTimedAnimation(s);
  UpdateAnimationTimer(s + 0x6d34);
  if ((*(u8 **)(target_021cad24 + 0xb2c))[256])
    SetSpriteAnimationIndex(s + 0x6dd8, 79);
  else
    SetSpriteAnimationIndex(s + 0x6dd8, 76);
  SetEntryAnimation(s + 0x54b8, 0, 0);
  CB cb = SceneThunk_CallMember38Virtual08_021e3440[37];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x5524) = cb;
  HideBgLayers_021e1984(s);
}
