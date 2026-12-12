/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSecondaryEntry ov024_021ef448_usa_SelectSecondaryEntry
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
#define LoadSceneBackgroundCharData target_02008a28
/* NAMES END */
typedef unsigned char u8;
extern "C" {
struct LayerState {
  u8 reserved[16];
  unsigned primary;
  u8 reserved2[0x138 - 0x14];
  unsigned secondary;
};
extern u8 gScreens[];
struct FlagRecord {
  char padding[0x138];
  volatile unsigned flags;
};
struct State {
  u8 padding[0x44768];
};
extern u8 gMainBg1[], gSubBg1[];
extern int target_021efa44[], target_021ef9a8[], target_021ef924[],
    target_021f111c[];
void LoadSceneBackgroundCharData(int, int, int, int), QueueCanvasToVram(u8 *, int, int),
    LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void SelectSecondaryEntry(u8 *state, int index) {
  if (index < 0) {
    ((FlagRecord *)gScreens)->flags =
        ((FlagRecord *)gScreens)->flags & ~2;
    return;
  }
  ((FlagRecord *)gScreens)->flags =
      ((FlagRecord *)gScreens)->flags | 2;
  QueueCanvasToVram(state + 0x44768 + target_021ef924[index] * 40, 37, 0);
  LoadTileResourceAt(gSubBg1, 0, state + 0x44894 + index * 20);
}
