/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAccessPointInfo ov030_02232d1c_usa_DrawAccessPointInfo
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Pt {
  u16 x, y;
};
struct Oam {
  u16 xy[2], attr;
};
struct Screen {
  void *pad[3], *canvas;
  Oam *primary[5], *secondary[5];
  u8 gap[10];
  u16 primaryTiles[3], secondaryTiles[4];
  u8 pad2, count;
};
struct State {
  u16 pad, id;
  Screen *screen;
};
extern "C" {
extern State target_02255738;
extern u8 target_0224eaf8[], target_0224eafc[], target_0224ecac[];
extern Pt target_0224ecce[];
extern void **target_0225576c[];
Oam *target_022427ac(int, int);
void target_02242718(int, int, Oam *);
int target_0208f7e8(int, int);
void target_022433a8(void *, int), target_02232dc4(int, int),
    target_02232f3c(int, int), target_02243454(void *), target_02232fc8();
int target_0223c9e4(int);
void *target_022427d8(int, int, int);
void target_02242540(void *, int, int, int), target_02242630(void *, int, int);
}
extern "C" void DrawAccessPointInfo() {
  int count, item, i, first, j;
  first = target_0208f7e8(target_02255738.id, 28);
  count = target_02255738.screen->count;
  target_022433a8(target_02255738.screen->canvas, 0);
  if (count > 5)
    count = 5;
  item = first;
  for (i = 0; i < count; i++, item++)
    target_02232dc4(item, i);
  for (j = 0; j < count; j++, first++)
    target_02232f3c(first, j);
  target_02243454(target_02255738.screen->canvas);
  target_02232fc8();
}
