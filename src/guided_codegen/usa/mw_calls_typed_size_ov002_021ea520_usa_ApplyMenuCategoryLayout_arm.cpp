struct Pair {
  int values[2];
};
typedef unsigned char u8;
struct Layout {
  short id, x, y;
  u8 width, height, pad[16];
  int icons[2];
  u8 rest[32];
};
extern "C" {
extern Layout target_021f0acc[][3], target_021ed9dc[][3];
extern int target_021a2c60;
void target_0200ea20(u8 *, int), target_020116a4(u8 *, int),
    target_021e194c(u8 *, int, int), target_021e1958(u8 *, int, int);
}

extern "C" void ov002_021ea520_usa_ApplyMenuCategoryLayout(u8 *scene,
                                                           int category) {
  target_0200ea20(scene + 0x4c54, 1);
  target_020116a4(scene + 0x4c54, 1);
  if (target_021a2c60 == 2) {
    target_0200ea20(scene + 0x500c, 0);
    target_0200ea20(scene + 0x55cc, 0);
  }
  for (int i = 0; i < 3; i++) {
    Layout *entry = &target_021f0acc[category][i];
    u8 *widget = scene + 0x4d2c + i * 368;
    target_021e194c(widget, target_021f0acc[category][i].x,
                    target_021f0acc[category][i].y);
    target_021e1958(widget, target_021f0acc[category][i].width,
                    target_021f0acc[category][i].height);
    *(Pair *)(scene + i * 368 + 0x4d98) =
        *(Pair *)target_021f0acc[category][i].icons;
    target_021e194c(scene + 0x4d2c + (i + 4) * 368,
                    (&target_021ed9dc[category][i])->x,
                    (&target_021ed9dc[category][i])->y);
  }
  switch (category) {
  case 0:
  case 1:
    break;
  case 2:
    target_0200ea20(scene + 0x500c, 0);
    target_0200ea20(scene + 0x55cc, 0);
    break;
  case 3:
    target_0200ea20(scene + 19756, 0);
    target_0200ea20(scene + 20124, 0);
    target_0200ea20(scene + 20492, 0);
    target_0200ea20(scene + 20860, 0);
    target_0200ea20(scene + 21228, 0);
    target_0200ea20(scene + 21596, 0);
    target_0200ea20(scene + 21964, 0);
    break;
  }
}
