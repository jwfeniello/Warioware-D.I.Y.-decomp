/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneProfileNames ov006_021e1278_usa_LoadSceneProfileNames
#define gSaveManager target_021a2d24
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void ShowControlWithParams(u8 *, int, int, int, int), SetSoundModeBySetting(u8 *, int),
    StopSoundStreamIfActive(u8 *), CallResetPitchDetector(u8 *);
}
extern "C" u8 gSaveManager[];

extern "C" void LoadSceneProfileNames(u8 *s) {
  {
    u8 *input = gSaveManager + 59;
    if (input) {
      for (int i = 0; i < 19; i++) {
        s[0x10b60 + i] = *input++;
      }
    }
  }
  {
    u8 *input = gSaveManager + 40;
    if (input) {
      for (int i = 0; i < 19; i++) {
        s[0x10b73 + i] = *input++;
      }
    }
  }
  s[0x11be0] = (*(int *)(target_021a4d24 + 0xb2c) & 1) ? 1 : 0;
}
