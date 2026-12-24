typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern int gScreens[], gShopView, gShopBooth, gShopOption;
extern Pair gShopSteps[];
void PlaceDisplayObject(u8 *, int x, int y), MoveDisplayObjectTo(u8 *, int, int, int, int),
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
  PlaceDisplayObject(scene + 0x18060, 255, 0);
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