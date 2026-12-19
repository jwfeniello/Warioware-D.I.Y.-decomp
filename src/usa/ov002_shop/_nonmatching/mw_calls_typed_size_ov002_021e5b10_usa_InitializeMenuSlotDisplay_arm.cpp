/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideInBoothOptionDisplay ov002_021e5b10_usa_InitializeMenuSlotDisplay
#define gScreens target_020c94f4
#define gShopSteps target_021ef7c0
#define gShopView target_020c0b64
#define gShopBooth target_021a2bdc
#define gShopOption target_021a2be0
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
#define LoadViewBackgrounds target_021e69a8
#define ShowBoothOptionLogo target_021e7200
/* NAMES END */
typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern int gScreens[], gShopView, gShopBooth, gShopOption;
extern Pair gShopSteps[];
void PlaceDisplayObject(u8 *, int), MoveDisplayObjectTo(u8 *, int, int, int, int),
    LoadViewBackgrounds(u8 *, int, int, int), ShowBoothOptionLogo(u8 *, int, int);
}

/* Slides the booth's picture and the logo of the selected option in on the
 * top screen: slotWidget runs from x 255 to 1 in 8 frames, and the BG and a
 * display window follow it. */
extern "C" void SlideInBoothOptionDisplay(u8 *scene) {
  gScreens[131] = 255;
  gScreens[133] = 256;
  gScreens[122] = 0;
  gScreens[143] = 0;
  PlaceDisplayObject(scene + 0x18060, 255);
  MoveDisplayObjectTo(scene + 0x18060, 1, 0, 8, 4);
  {
    Pair p = gShopSteps[70];
    p.v[1] -= 112;
    *(Pair *)(scene + 0x180bc) = p;
  }
  {
    Pair p = gShopSteps[69];
    p.v[1] -= 112;
    *(Pair *)(scene + 0x18114) = p;
  }
  LoadViewBackgrounds(scene, *(int *)(scene + 0x2dc44), gShopView != 1, 0);
  ShowBoothOptionLogo(scene, gShopBooth, gShopOption);
}