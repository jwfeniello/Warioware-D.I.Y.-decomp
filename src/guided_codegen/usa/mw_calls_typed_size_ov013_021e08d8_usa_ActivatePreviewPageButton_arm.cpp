/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivatePreviewPageButton ov013_021e08d8_usa_ActivatePreviewPageButton
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ActivateButtonAndPlaySound target_02037bd4
#define HideBgLayers_021e1984 target_021e1984
#define RestartControlAnimation target_0200f274
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define InitTempoTiming target_020346e8
#define PositionArrangementTimelineMarkers target_021e1d4c
#define SetPreviewPlaybackTimedAnimation target_021e1e60
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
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

extern "C" void ActivatePreviewPageButton(u8 *s, u8 *w) {
  if (*(short *)(s + 0x265e) == 1) {
    ActivateButtonAndPlaySound(s, w, 0, 1, 0);
    RestartControlAnimation(s + 56, 8);
    CB cb = SceneThunk_CallMember38Virtual08_021e3440[34];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(s + 236) = cb;
    s[88] |= 128;
    return;
  }
  ResetMenuSoundState(target_020ca010, 16);
  if (s[0x18628]) {
    s[0x18628] = 0;
    target_0219f010[0xd3] = 0;
    HideBgLayers_021e1984(s);
  }
  if (target_021a2c24 == 1)
    ActivateButtonAndPlaySound(s, w, 0, 3, 0);
  else
    ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  ShowControlWithParams(s + 0xc690, 2, 16, 8, 1);
  CB cb = SceneThunk_CallMember38Virtual08_021e3440[14];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0xc744) = cb;
}
