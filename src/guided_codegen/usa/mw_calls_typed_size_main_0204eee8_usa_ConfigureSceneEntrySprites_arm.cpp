#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct SceneEntry {
  u8 data[4], flag, pad[23];
};
extern "C" {
extern MemberCallbackRecord target_020c28d0[];
void target_0204f530(SceneEntry *, int), target_0204f558(SceneEntry *, int),
    target_0204f500(SceneEntry *, int, int), target_0204f580(SceneEntry *);
u8 *target_0204f4e0(SceneEntry *, int);
int target_02088374(void *, int), target_0204f2b4(int);
void target_0200f274(u8 *, int), target_02005ba4(u8 *, int);
}

extern "C" void main_0204eee8_usa_ConfigureSceneEntrySprites(u8 *scene,
                                                             int index,
                                                             int mode,
                                                             int layout) {
  if (index < 0 || index >= 91)
    return;
  switch (mode) {
  case 0:
    break;
  case 1:
    target_0204f530((((SceneEntry *)(scene + 0xc060)) + index), 0);
    target_0204f558((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 2:
    target_0204f530((((SceneEntry *)(scene + 0xc060)) + index), 0);
    target_0204f558((((SceneEntry *)(scene + 0xc060)) + index), 1);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 3:
    target_0204f530((((SceneEntry *)(scene + 0xc060)) + index), 0);
    target_0204f558((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 1;
    break;
  case 4:
    target_0204f530((((SceneEntry *)(scene + 0xc060)) + index), 1);
    target_0204f558((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  case 5:
    target_0204f530((((SceneEntry *)(scene + 0xc060)) + index), 1);
    target_0204f558((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 1;
    break;
  case 6:
    target_0204f530((((SceneEntry *)(scene + 0xc060)) + index), 2);
    target_0204f558((((SceneEntry *)(scene + 0xc060)) + index), 0);
    (((SceneEntry *)(scene + 0xc060)) + index)->flag = 0;
    break;
  }
  switch (layout) {
  case 0:
  default:
    for (int i = 0; i < 3; i++)
      target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), i, 0);
    break;
  case 1: {
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 0, 1);
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 1, 1);
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 2, 0);
    break;
  }
  case 2: {
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 0, 1);
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 1, 1);
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 2, 1);
    target_0204f580((((SceneEntry *)(scene + 0xc060)) + index));
    u8 *sprite = target_0204f4e0((((SceneEntry *)(scene + 0xc060)) + index), 2);
    if (sprite) {
      u8 *data = *(u8 **)(sprite + 4);
      if (data) {
        int resource = target_02088374(*(void **)(scene + 0x24d4),
                                       *(unsigned short *)(data + 8));
        target_0200f274(sprite, (unsigned short)target_0204f2b4(resource));
        MemberCallbackRecord callback = target_020c28d0[1];
        callback.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(sprite + 0xb4) = callback;
        int sound = *(short *)(data + 0x14);
        if (sound != -1)
          target_02005ba4(scene + 0x120, sound);
      }
    }
    break;
  }
  case 3: {
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 0, 0);
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 1, 0);
    target_0204f500((((SceneEntry *)(scene + 0xc060)) + index), 2, 1);
    u8 *sprite = target_0204f4e0((((SceneEntry *)(scene + 0xc060)) + index), 2);
    if (sprite) {
      u8 *data = *(u8 **)(sprite + 4);
      if (data) {
        int resource = target_02088374(*(void **)(scene + 0x24d4),
                                       *(unsigned short *)(data + 8));
        target_0200f274(sprite, (unsigned short)target_0204f2b4(resource));
        MemberCallbackRecord callback = target_020c28d0[2];
        callback.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(sprite + 0xb4) = callback;
        int sound = *(short *)(data + 0x14);
        if (sound != -1)
          target_02005ba4(scene + 0x120, sound);
      }
    }
    break;
  }
  }
}
