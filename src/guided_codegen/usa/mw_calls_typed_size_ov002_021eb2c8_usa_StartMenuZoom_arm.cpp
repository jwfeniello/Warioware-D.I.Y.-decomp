/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuZoom ov002_021eb2c8_usa_StartMenuZoom
#define gScreens target_020c94f4
#define SetMenuZoomScale target_021eb3fc
/* NAMES END */
typedef unsigned char u8;
struct Zoom {
  u8 pad[0x2dc78];
  int target, current, increment;
};
struct Display {
  int pad[4];
  unsigned flags;
  int rest[36];
  int x, y;
};
extern "C" {
extern Display gScreens;
extern int target_021a2bdc, target_021a2be0, target_021ed36c[],
    target_021ed37c[], target_021ed2b8[], target_021ed2c4[], target_021ed38c[],
    target_021ed39c[];
void SetMenuZoomScale(Zoom *);
}

extern "C" void StartMenuZoom(Zoom *scene, int target,
                                                 int current, int mode) {
  Display *display = &gScreens;
  scene->target = target;
  scene->current = current;
  scene->increment = (scene->target - scene->current) / 8;
  SetMenuZoomScale(scene);
  switch (mode) {
  case 1: {
    int i = target_021a2bdc;
    if (i < 0 || i >= 4)
      return;
    display->x = target_021ed36c[i];
    display->y = target_021ed37c[i];
    break;
  }
  case 2:
  case 3: {
    int i;
    int j = target_021a2be0;
    if (j < 0 || j >= 3)
      return;
    i = target_021a2bdc;
    int x = target_021ed2b8[j];
    int y = target_021ed2c4[j];
    display->x = x + target_021ed38c[target_021a2bdc];
    display->y = y + target_021ed39c[target_021a2bdc];
    break;
  }
  }
}
