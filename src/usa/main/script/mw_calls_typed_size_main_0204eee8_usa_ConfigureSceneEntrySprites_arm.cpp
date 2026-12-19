/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeEventObject main_0204eee8_usa_ConfigureSceneEntrySprites
#define ShowEventObjectSprite target_0204f500
#define SetEventObjectAnimation target_0204f530
#define SetEventObjectFrame target_0204f558
#define gEventSceneCallbacks target_020c28d0
#define GetEventObjectSprite target_0204f4e0
#define GetArrayElement16 target_02088374
#define GetAnimationFrameCount target_0204f2b4
#define StartMotionDelay target_0200f274
#define PlaySoundEffect target_02005ba4
#define DrawEventObjectFrame target_0204f580
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
struct SceneEntry {
  u8 data[4], flag, pad[23];
};
extern "C" {
extern MemberCallbackRecord gEventSceneCallbacks[];
void SetEventObjectAnimation(SceneEntry *, int), SetEventObjectFrame(SceneEntry *, int),
    ShowEventObjectSprite(SceneEntry *, int, int), DrawEventObjectFrame(SceneEntry *);
u8 *GetEventObjectSprite(SceneEntry *, int);
int GetArrayElement16(void *, int), GetAnimationFrameCount(int);
void StartMotionDelay(u8 *, int), PlaySoundEffect(u8 *, int);
}

extern "C" void ChangeEventObject(u8 *scene,
                                                             int index,
                                                             int mode,
                                                             int layout) {
  if (index < 0 || index >= 91)
    return;
  switch (mode) {
  case 0:
    break;
  case 1:
    SetEventObjectAnimation((((SceneEntry *)(scene + 0xc060)) + index), 0);
    SetEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 2:
    SetEventObjectAnimation((((SceneEntry *)(scene + 0xc060)) + index), 0);
    SetEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index), 1);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 3:
    SetEventObjectAnimation((((SceneEntry *)(scene + 0xc060)) + index), 0);
    SetEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 1;
    break;
  case 4:
    SetEventObjectAnimation((((SceneEntry *)(scene + 0xc060)) + index), 1);
    SetEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 5:
    SetEventObjectAnimation((((SceneEntry *)(scene + 0xc060)) + index), 1);
    SetEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 1;
    break;
  case 6:
    SetEventObjectAnimation((((SceneEntry *)(scene + 0xc060)) + index), 2);
    SetEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  }
  switch (layout) {
  case 0:
  default:
    for (int i = 0; i < 3; i++)
      ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), i, 0);
    break;
  case 1: {
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 0, 1);
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 1, 1);
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 2, 0);
    break;
  }
  case 2: {
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 0, 1);
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 1, 1);
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 2, 1);
    DrawEventObjectFrame((((SceneEntry *)(scene + 0xc060)) + index));
    u8 *sprite = GetEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 2);
    if (sprite) {
      u8 *data = *(u8 **)(sprite + 4);
      if (data) {
        int resource = GetArrayElement16(*(void **)(scene + 0x24d4),
                                       *(unsigned short *)(data + 8));
        StartMotionDelay(sprite, (unsigned short)GetAnimationFrameCount(resource));
        MemberCallbackRecord callback = gEventSceneCallbacks[1];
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
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 0, 0);
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 1, 0);
    ShowEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 2, 1);
    u8 *sprite = GetEventObjectSprite((((SceneEntry *)(scene + 0xc060)) + index), 2);
    if (sprite) {
      u8 *data = *(u8 **)(sprite + 4);
      if (data) {
        int resource = GetArrayElement16(*(void **)(scene + 0x24d4),
                                       *(unsigned short *)(data + 8));
        StartMotionDelay(sprite, (unsigned short)GetAnimationFrameCount(resource));
        MemberCallbackRecord callback = gEventSceneCallbacks[2];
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
