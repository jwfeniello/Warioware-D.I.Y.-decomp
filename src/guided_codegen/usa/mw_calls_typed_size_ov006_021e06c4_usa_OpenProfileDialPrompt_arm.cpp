/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenProfileDialPrompt ov006_021e06c4_usa_OpenProfileDialPrompt
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_020386ec target_020386ec
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void ShowControlWithParams(u8 *, int, int, int, int), SetSoundModeBySetting(u8 *, int),
    StopSoundStreamIfActive(u8 *), CallResetPitchDetector(u8 *);
}
extern "C" {
void SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     int, int, int, int, int, int),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, int, int, int, int, int);
}

extern "C" void OpenProfileDialPrompt(u8 *s) {
  int msg = GetMessageString(gMessageBank, 0x18000d);
  SetSelectionPromptLayout(s, 7, 3, 18, 18, 10, 5, 12, 6, s + 0x2514, msg, 768, 0, 1, 2,
                  11, 12);
  MemberCallbackRecord cb = target_021e17a0[11];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(s, s + 0x40f8, cb);
  UpdateAnimationTimer(s + 0x4364);
  *(short *)(s + 0x4378) = 0;
  *(short *)(s + 0x437a) = 0;
  ActivateButtonAndPlaySound(s, s + 0x44b0, 0, 0, 0);
  *(short *)(s + 0x44c4) = 128;
  s[0x458e] = 0;
  u8 *track = s + 0x44d4;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotionDefault(track, 0, -1, 0, 0, 1);
    StartWidgetMotionDefault(track, 30, -1, 25, 0, 1);
    StartWidgetMotionDefault(track, 90, -1, -25, 0, 1);
    StartWidgetMotionDefault(track, 120, -1, 0, 0, 1);
    track[8] |= 2;
  }
  s[0x41f0] &= ~128;
}
