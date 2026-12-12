/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPrimaryResource ov024_021ef100_usa_SelectPrimaryResource
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gSubBg1 target_021a0b34
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
struct LayerState {
  u8 reserved[16];
  unsigned primary;
  u8 reserved2[0x138 - 0x14];
  unsigned secondary;
};
extern LayerState gScreens;
extern u8 gMainBg1[], gSubBg1[];
extern int target_021efa44[], target_021ef9a8[], target_021ef924[],
    target_021f111c[];
void LoadSceneBackgroundCharData(int, int, int, int), QueueCanvasToVram(u8 *, int, int),
    LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void SelectPrimaryResource(u8 *state, int index) {
  if (index < 0) {
    gScreens.primary &= ~2;
    return;
  }
  gScreens.primary |= 2;
  LoadSceneBackgroundCharData(21, target_021f111c[target_021efa44[index]], 0, 1);
  LoadTileResourceAt(gMainBg1, 0, state + 0x42354 + index * 20);
}
