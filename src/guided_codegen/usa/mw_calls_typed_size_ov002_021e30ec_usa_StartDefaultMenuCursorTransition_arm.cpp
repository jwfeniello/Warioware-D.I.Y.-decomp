/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitShop ov002_021e30ec_usa_StartDefaultMenuCursorTransition
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define ClearBuffer100 target_0202d760
#define CommitSaveWithWorkerSync target_0202c25c
#define StartClosingFade target_021e63c8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[], target_020c0b56;
extern int gShopEntryMode;
extern MemberCallbackRecord gShopSteps[];
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int), ClearBuffer100(u8 *),
    CommitSaveWithWorkerSync(u8 *), StartClosingFade(ShopScene *, MemberCallbackRecord, int);
}

/* Press callback of the exit button: presses it, clears the first 0x100
 * bytes of work buffer 0 (the creation header), sets data_020c0b56, saves
 * in entry mode 0 when the save is dirty (SaveManager.dirty at
 * gSaveManagerHigh + 0xB08), and starts the closing transition, after
 * which SaveAndReleaseScene (gShopSteps[SHOP_STEP_RELEASE]) ends the scene. */
extern "C" void ExitShop(ShopScene *scene,
                                                                    int button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  if (data)
    ClearBuffer100(data);
  target_020c0b56 = 1;
  if (gShopEntryMode == 0 && gSaveManagerHigh[0xb08])
    CommitSaveWithWorkerSync(gSaveManager);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_RELEASE];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  StartClosingFade(scene, p, 0);
}
