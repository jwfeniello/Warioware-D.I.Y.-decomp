/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseCreationMenuDestination ov012_021e6b84_usa_ChooseCreationMenuDestination
#define RequestSceneMode target_02002298
#define IsObjectSlotUsed target_02030964
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define ClearBackgroundBuffer target_0202ea58
#define CreateMicrogameObject target_0202ea98
#define ResetCreationPreviewControls target_021e2acc
#define ClearEntryFlag target_0202ec8c
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern struct { u8 pad[0xb2c]; u8 *p; } target_021cad24;
extern u8 target_0219f0e3, *target_021cb850, *target_021a2be8, *gMusicEditSong, *target_021a2c4c;
extern int target_021a2ca8, target_021a2c94, target_021a2c68, target_021a2c64, target_021a2c24, target_021a2ba0, gMusicEditPatternIndex, target_021a2c40, target_020c0b60;
void RequestSceneMode(u8 *, int), ClearBackgroundBuffer(u8 *), CreateMicrogameObject(u8 *, int, int), ResetCreationPreviewControls(u8 *, u8 *), ClearEntryFlag(u8 *, int);
int IsObjectSlotUsed(u8 *, int);
unsigned short GetFreeObjectTileCount(u8 *);
}

extern "C" void ChooseCreationMenuDestination(u8 *scene) {
  u8 *flag = &target_0219f0e3;
  *flag = 0;
  switch (*(short *)(scene + 0x296a)) {
  case 0:
    if (!target_021a2ca8) {
      RequestSceneMode(*(u8 **)(scene + 16), 11);
      target_021a2c94 = 0;
      ClearBackgroundBuffer(target_021cad24.p);
    } else {
      u8 **save = &target_021cb850;
      if (IsObjectSlotUsed(*save, target_021a2ca8 - 1) || GetFreeObjectTileCount(*save)) {
        RequestSceneMode(*(u8 **)(scene + 16), 14);
        if (IsObjectSlotUsed(*save, target_021a2ca8 - 1)) {
          target_021a2c68 = 1;
        } else {
          CreateMicrogameObject(*save, target_021a2ca8 - 1, 0);
          target_021a2c68 = 0;
        }
        target_021a2c64 = target_021a2ca8 - 1;
        target_021a2ba0 = -(target_021a2c24 == 1);
      }
    }
    break;
  case 1: {
    ResetCreationPreviewControls(scene, 0);
    RequestSceneMode(*(u8 **)(scene + 16), 12);
    u8 **save = (u8 **)((u8 *)&target_021cb850 + 0);
    ClearEntryFlag(*save, 0);
    target_021a2be8 = *save;
    gMusicEditSong = *save + 0xb95a;
    target_021a2c4c = *save + 0xea6c;
    gMusicEditPatternIndex = 0;
    target_021a2c40 = 0;
    target_020c0b60 = -1;
    break;
  }
  case 2:
    RequestSceneMode(*(u8 **)(scene + 16), 13);
    break;
  }
  *flag = 0;
}
