/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRoundSceneData ov020_021e490c_usa_LoadRoundSceneData
#define LoadSaveRecordToBuffer target_0202be60
#define BuildTextGlyphs target_020123a0
#define LoadTwoResources target_0200136c
#define ReadSaveRecordFromCard target_0202bcd0
#define RestartMicrogameRuntime target_01ff9d5c
#define DrawRemappedSpriteText target_02039bd8
#define SetSceneObjectOrder target_02033aa0
#define WriteTileRegionIfLoaded target_0203416c
#define BuildObjectAnimationTiles target_02034190
#define LoadSoundDataWhenIdle target_02005fb0
#define ClearTextFieldTerminator target_020315e4
/* NAMES END */

typedef unsigned char u8;
struct SaveState {
  u8 pad[0xb54];
  int slot;
};
extern "C" {
extern SaveState target_021cad24;
extern u8 target_021a2d24[], target_021a5d24[], target_021e8078[],
    target_020ca010[], *target_021a2c54;
extern int target_021a2c38, target_021a2c78, target_021a2cac, *target_020c0b74,
    target_021e7610[];
void LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int), LoadTwoResources(u8 *),
    ReadSaveRecordFromCard(u8 *, u8 *, int, int), RestartMicrogameRuntime(u8 *),
    DrawRemappedSpriteText(u8 *, u8 *, int, int, int, int),
    SetSceneObjectOrder(u8 *, u8 *, int), WriteTileRegionIfLoaded(u8 *),
    BuildObjectAnimationTiles(u8 *), LoadSoundDataWhenIdle(u8 *, int, int),
    BuildTextGlyphs(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    u8 *, int, int, int);
int ClearTextFieldTerminator(u8 *);
}
extern "C" void LoadRoundSceneData(u8 *self) {
  switch (target_021a2c38) {
  case 0:
  case 1:
  case 3:
  case 5:
  case 6:
  case 7:
  case 11:
    break;
  case 2:
  case 10:
    LoadSaveRecordToBuffer(target_021a2d24, target_021a5d24, 0,
                    *(int *)(self + 0x411b8), *(int *)(self + 0x411bc));
    break;
  case 8:
    LoadSaveRecordToBuffer(target_021a2d24, target_021a5d24, 0, 8,
                    target_021cad24.slot);
    break;
  case 9:
    LoadSaveRecordToBuffer(target_021a2d24, target_021a5d24, 0, 9,
                    target_021cad24.slot);
    break;
  case 4:
    LoadTwoResources(target_021e8078);
    ReadSaveRecordFromCard(
        target_021a2d24, target_021a5d24, 0,
        target_020c0b74[*(int *)(self + 0x411f8) % target_021a2cac]);
    break;
  }
  *(u8 **)(self + 0xd640) = target_021a2c54;
  switch (target_021a2c38) {
  case 2:
    if (target_021a2c78 == 20)
      self[0xd684] = 1;
    break;
  }
  *(u8 **)(self + 0xd644) = self + 0x3f824;
  RestartMicrogameRuntime(self + 0xd640);
  self[0xd665] = 1;
  self[0xd664] = target_021a2c54[0xe605] == 2 || self[0x409b1];
  *(int *)(self + 0x41200) = target_021e7610[target_021a2c54[0xe605]];
  *(int *)(self + 0x411ec) = *(int *)(self + 0x411e4);
  DrawRemappedSpriteText(self + 0x2abc, self + 0x41224,
                  ClearTextFieldTerminator(target_021a2c54), 0, 9, 0);
  SetSceneObjectOrder(self + 0x3f824, target_021a2c54, 24);
  WriteTileRegionIfLoaded(self + 0x3f824);
  BuildObjectAnimationTiles(self + 0x3f824);
  u8 *first = target_021a2c54;
  first[0x34] = 0;
  u8 *second = target_021a2c54;
  second[0x5a] = 0;
  BuildTextGlyphs(self + 0xc9a4, *(int *)(self + 0x24e0), 640, 13, 15, 2, 32,
                  16, 16, first + 0x1c, 1, self + 0x41224, 1, 0, 1);
  BuildTextGlyphs(self + 0xca80, *(int *)(self + 0x24e0), 640, 25, 15, 2, 32,
                  16, 16, second + 0x48, 1, self + 0x41224, 1, 1, 1);
  if (target_021a2c38 == 2 && target_021a2c78 == 1) {
    int n = *(int *)(self + 0x4120c) % 13;
    LoadSoundDataWhenIdle(target_020ca010, 1 + (n & 1), 38 + n);
  }
}
