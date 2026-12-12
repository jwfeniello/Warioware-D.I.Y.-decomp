/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMenuCategoryLayout ov002_021ea520_usa_ApplyMenuCategoryLayout
#define SetControlVisibility target_0200ea20
#define SetSpritePosition_021e194c target_021e194c
#define SetWidgetListVisibility target_020116a4
#define SetMenuItemPosition1A target_021e1958
/* NAMES END */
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
void SetControlVisibility(u8 *, int), SetWidgetListVisibility(u8 *, int),
    SetSpritePosition_021e194c(u8 *, int, int), SetMenuItemPosition1A(u8 *, int, int);
}

extern "C" void ApplyMenuCategoryLayout(u8 *scene,
                                                           int category) {
  SetControlVisibility(scene + 0x4c54, 1);
  SetWidgetListVisibility(scene + 0x4c54, 1);
  if (target_021a2c60 == 2) {
    SetControlVisibility(scene + 0x500c, 0);
    SetControlVisibility(scene + 0x55cc, 0);
  }
  for (int i = 0; i < 3; i++) {
    Layout *entry = &target_021f0acc[category][i];
    u8 *widget = scene + 0x4d2c + i * 368;
    SetSpritePosition_021e194c(widget, target_021f0acc[category][i].x,
                    target_021f0acc[category][i].y);
    SetMenuItemPosition1A(widget, target_021f0acc[category][i].width,
                    target_021f0acc[category][i].height);
    *(Pair *)(scene + i * 368 + 0x4d98) =
        *(Pair *)target_021f0acc[category][i].icons;
    SetSpritePosition_021e194c(scene + 0x4d2c + (i + 4) * 368,
                    (&target_021ed9dc[category][i])->x,
                    (&target_021ed9dc[category][i])->y);
  }
  switch (category) {
  case 0:
  case 1:
    break;
  case 2:
    SetControlVisibility(scene + 0x500c, 0);
    SetControlVisibility(scene + 0x55cc, 0);
    break;
  case 3:
    SetControlVisibility(scene + 19756, 0);
    SetControlVisibility(scene + 20124, 0);
    SetControlVisibility(scene + 20492, 0);
    SetControlVisibility(scene + 20860, 0);
    SetControlVisibility(scene + 21228, 0);
    SetControlVisibility(scene + 21596, 0);
    SetControlVisibility(scene + 21964, 0);
    break;
  }
}
