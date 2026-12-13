/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPrimarySceneFrame ov022_021eb180_usa_SetPrimarySceneFrame
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
typedef unsigned char u8;
struct Display {
  u8 pad[16];
  unsigned first;
  u8 pad2[0x124];
  unsigned second;
};
extern "C" {
extern Display gScreens;
extern int target_021ed1c4[];
extern u8 target_021a0af8[];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void SetPrimarySceneFrame(u8 *scene, int frame) {
  if (frame < 0) {
    gScreens.first &= ~4;
    return;
  }
  gScreens.first |= 4;
  LoadSceneBackgroundCharData(22, target_021ed1c4[frame], 0, 1);
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x425c8 + frame * 20);
}
