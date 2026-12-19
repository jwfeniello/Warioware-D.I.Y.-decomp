/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEventScript main_0204ed34_usa_BindSceneScriptControls
#define gEventSceneCallbacks target_020c28d0
#define gEventHandLayout target_020b86d8
#define AddDisplayChild target_02010eb0
#define SetUpSceneBalloon target_02039d9c
#define HideControlAndRefresh target_02045e50
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define SetUpEventProcSprite target_02046ca8
#define ResumeTutorialScript target_02046d6c
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gEventSceneCallbacks[];
extern u8 gEventHandLayout[];
void AddDisplayChild(u8 *, u8 *), SetUpSceneBalloon(u8 *), HideControlAndRefresh(u8 *),
    SetSpriteAnimParams(u8 *, int, int, int), SetControlVisibility(u8 *, int),
    SetUpEventProcSprite(u8 *, int, int, int, int);
int ResumeTutorialScript(u8 *);
}
struct Head {
  u8 pad[0x38];
};
struct Parent {
  int tag;
};
struct Scene : Head, Parent {};
struct Control {
  virtual void unused0();
  virtual void unused1();
  virtual void unused2();
  virtual void unused3();
  virtual void unused4();
  virtual void unused5();
  virtual void unused6();
  virtual void unused7();
  virtual void unused8();
  virtual void unused9();
  virtual void unused10();
  virtual void unused11();
  virtual void unused12();
  virtual void unused13();
  virtual void bind(const void *, u8 *);
};

extern "C" void StartEventScript(u8 *scene) {
  AddDisplayChild(scene + 0x38, scene + 0xbd50);
  if (ResumeTutorialScript(scene + 0xbd50)) {
    SetUpSceneBalloon(scene);
    *(u8 **)(scene + 0xf34) = (u8 *)(Parent *)(Scene *)scene;
    {
      MemberCallbackRecord callback = gEventSceneCallbacks[3];
      callback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0xf80) = callback;
    }
    HideControlAndRefresh(scene + 0xb884);
    *(u8 **)(scene + 0xb8dc) = (u8 *)(Parent *)(Scene *)scene;
    SetSpriteAnimParams(scene + 0xb714, *(int *)(scene + 0x24d0),
                    *(int *)(scene + 0x24d4), 0);
    ((Control *)(scene + 0xb714))
        ->bind(gEventHandLayout, (u8 *)(Parent *)(Scene *)scene);
    SetControlVisibility(scene + 0xb714, 0);
    SetUpEventProcSprite(scene + 0xbd50, *(int *)(scene + 0x24d0),
                    *(int *)(scene + 0x24d4), 0, 38);
    *(u8 **)(scene + 0xbda8) = (u8 *)(Parent *)(Scene *)scene;
    *(u8 **)(scene + 0xbe68) = scene + 0xbc74;
    *(u8 **)(scene + 0xbe70) = scene + 0xb714;
    *(u8 **)(scene + 0xbe6c) = scene + 0xedc;
    *(u8 **)(scene + 0xbe74) = scene + 0xb884;
    *(u8 **)(scene + 0xbe64) = scene + 0x19c;
    {
      MemberCallbackRecord callback = gEventSceneCallbacks[7];
      callback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0xc030) = callback;
    }
    {
      MemberCallbackRecord callback = gEventSceneCallbacks[4];
      callback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0xc038) = callback;
    }
    {
      MemberCallbackRecord callback = gEventSceneCallbacks[8];
      callback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0xc040) = callback;
    }
  }
}
