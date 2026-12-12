/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e2344 ov016_021e2344_usa_UpdateSceneControls
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define ReloadBackgroundPalettes target_02009b8c
#define ShowControlWithParams target_02012198
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gScreens[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 target_021e53f0[];
int GetSpriteShapeSizeIndex(int);
void ReloadBackgroundPalettes(u8 *);
void SetControlVisibility(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
void SetSceneControlsVisibility_021e2e78(u8 *);
}
extern "C" void UpdateSceneControls_021e2344(u8 *editor) {
  int result16 = GetSpriteShapeSizeIndex(36);
  *(short *)((*(int *)(((result16 * 12 + gPalettes) + 4)) + 0)) = 0;
  int result48 = GetSpriteShapeSizeIndex(20);
  *(short *)((*(int *)(((result48 * 12 + gPalettes) + 4)) + 0)) = 0;
  ReloadBackgroundPalettes(gBgLayers);
  *(int *)(gScreens + 0x138) = 16;
  *(int *)(gScreens + 0x10) = 18;
  SetSceneControlsVisibility_021e2e78(editor);
  SetControlVisibility(editor + 0x7280, 0);
  SetControlVisibility(editor + 0x8ca0, 0);
  ShowControlWithParams(editor + 0xc2d4, 1, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e53f0 + 0xf0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc388) = callback;
  }
}
