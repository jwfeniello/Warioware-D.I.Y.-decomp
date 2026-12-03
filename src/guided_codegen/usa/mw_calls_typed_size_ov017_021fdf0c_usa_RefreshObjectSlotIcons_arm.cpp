typedef unsigned char u8;
struct Widget {
  u8 pad[200], image[156];
  unsigned short low : 12, palette : 4;
  u8 unused[6];
  short layer;
  u8 tail[2];
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64;
void target_01ff81c4(void *), target_01ff81fc(void *),
    target_01ff82f0(void *, int, int), target_01ff8398(void *, int),
    target_0202cce8(u8 *, void *, int, int), target_01ff8724(void *, int, int);
int target_02030964(u8 *, int), target_02030f50(u8 *, int),
    target_0200aa84(void *);
}
extern "C" u8 *target_021cb850;

extern "C" {
extern unsigned char target_021cad24[], target_021a2d24[];
}

extern "C" void ov017_021fdf0c_usa_RefreshObjectSlotIcons(u8 *scene) {
  int canvas[10];
  target_01ff81c4(canvas);
  target_01ff82f0(canvas, 4, 4);
  target_01ff8398(canvas, 0);
  for (int i = 0; i < 15; i++) {
    if (target_02030964((*(unsigned char **)(target_021a2d24 + 0x28b2c)), i)) {
      u8 *save = (*(unsigned char **)(target_021a2d24 + 0x28b2c));
      target_0202cce8(save, canvas, i, target_02030f50(save, i));
      Widget *w = &((Widget *)(scene + 0x6840))[i];
      target_01ff8724(canvas, w->layer | 8, target_0200aa84(w->image) << 7);
      u8 selected = i == target_021a2c64 ? 1 : 0;
      w->palette = selected;
    }
  }
  target_01ff81fc(canvas);
}
