/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneBackground ov026_021ec000_usa_SetSceneBackground
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */

typedef unsigned char u8;
extern "C" {
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x54];
  int priority;
  u8 p3[0xcc];
  unsigned secondary;
};
extern Display target_020c94f4;
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
extern int target_021ecb74[], target_021ed338[];
extern u8 target_021a0ae4[];
}
extern "C" void SetSceneBackground(u8 *scene, int frame) {
  target_020c94f4.primary |= 2;
  target_020c94f4.priority = 1;
  LoadSceneBackgroundCharData(21, target_021ed338[target_021ecb74[frame]], 0, 1);
  LoadTileResourceAt(target_021a0ae4, 0, scene + 0x42474 + frame * 20);
}
