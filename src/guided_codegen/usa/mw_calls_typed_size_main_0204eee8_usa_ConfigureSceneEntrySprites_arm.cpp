/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneEntrySprites main_0204eee8_usa_ConfigureSceneEntrySprites
#define SetSceneEntryChildVisibility target_0204f500
#define SetSpriteParam08 target_0204f530
#define SetSpriteParam0C target_0204f558
#define GetSlotValue3Alt target_0204f4e0
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ApplySpriteEntryParams target_0204f580
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct SceneEntry {
  u8 data[4], flag, pad[23];
};
extern "C" {
extern MemberCallbackRecord target_020c28d0[];
void SetSpriteParam08(SceneEntry *, int), SetSpriteParam0C(SceneEntry *, int),
    SetSceneEntryChildVisibility(SceneEntry *, int, int), ApplySpriteEntryParams(SceneEntry *);
u8 *GetSlotValue3Alt(SceneEntry *, int);
int GetArrayElement16(void *, int), SumAnimFrameDurations(int);
void RestartControlAnimation(u8 *, int), PlaySoundEffect(u8 *, int);
}

extern "C" void ConfigureSceneEntrySprites(u8 *scene,
                                                             int index,
                                                             int mode,
                                                             int layout) {
  if (index < 0 || index >= 91)
    return;
  switch (mode) {
  case 0:
    break;
  case 1:
    SetSpriteParam08((((SceneEntry *)(scene + 0xc060)) + index), 0);
    SetSpriteParam0C((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 2:
    SetSpriteParam08((((SceneEntry *)(scene + 0xc060)) + index), 0);
    SetSpriteParam0C((((SceneEntry *)(scene + 0xc060)) + index), 1);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 3:
    SetSpriteParam08((((SceneEntry *)(scene + 0xc060)) + index), 0);
    SetSpriteParam0C((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 1;
    break;
  case 4:
    SetSpriteParam08((((SceneEntry *)(scene + 0xc060)) + index), 1);
    SetSpriteParam0C((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 5:
    SetSpriteParam08((((SceneEntry *)(scene + 0xc060)) + index), 1);
    SetSpriteParam0C((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 1;
    break;
  case 6:
    SetSpriteParam08((((SceneEntry *)(scene + 0xc060)) + index), 2);
    SetSpriteParam0C((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  }
  switch (layout) {
  case 0:
  default:
    for (int i = 0; i < 3; i++)
      SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), i, 0);
    break;
  case 1: {
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 0, 1);
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 1, 1);
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 2, 0);
    break;
  }
  case 2: {
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 0, 1);
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 1, 1);
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 2, 1);
    ApplySpriteEntryParams((((SceneEntry *)(scene + 0xc060)) + index));
    u8 *sprite = GetSlotValue3Alt((((SceneEntry *)(scene + 0xc060)) + index), 2);
    if (sprite) {
      u8 *data = *(u8 **)(sprite + 4);
      if (data) {
        int resource = GetArrayElement16(*(void **)(scene + 0x24d4),
                                       *(unsigned short *)(data + 8));
        RestartControlAnimation(sprite, (unsigned short)SumAnimFrameDurations(resource));
        MemberCallbackRecord callback = target_020c28d0[1];
        callback.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(sprite + 0xb4) = callback;
        int sound = *(short *)(data + 0x14);
        if (sound != -1)
          PlaySoundEffect(scene + 0x120, sound);
      }
    }
    break;
  }
  case 3: {
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 0, 0);
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 1, 0);
    SetSceneEntryChildVisibility((((SceneEntry *)(scene + 0xc060)) + index), 2, 1);
    u8 *sprite = GetSlotValue3Alt((((SceneEntry *)(scene + 0xc060)) + index), 2);
    if (sprite) {
      u8 *data = *(u8 **)(sprite + 4);
      if (data) {
        int resource = GetArrayElement16(*(void **)(scene + 0x24d4),
                                       *(unsigned short *)(data + 8));
        RestartControlAnimation(sprite, (unsigned short)SumAnimFrameDurations(resource));
        MemberCallbackRecord callback = target_020c28d0[2];
        callback.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(sprite + 0xb4) = callback;
        int sound = *(short *)(data + 0x14);
        if (sound != -1)
          PlaySoundEffect(scene + 0x120, sound);
      }
    }
    break;
  }
  }
}
