/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSpriteScale ov020_021e3014_usa_UpdateSceneSpriteScale
#define SetControlVisibility target_0200ea20
#define SetWidgetSpritePriority target_0200a90c
#define LinearInterpolate target_0200c4b8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int), SetWidgetSpritePriority(u8 *);
int LinearInterpolate(int, int, int, int, int);
}
extern "C" void UpdateSceneSpriteScale(u8 *self) {
  int pos = *(int *)(self + 0x411e4);
  if (pos < 0x69000 || pos > 0xa5000) {
    SetControlVisibility(self + 0x2abc, 0);
    return;
  }
  if (pos < 0x78000) {
    int scale = LinearInterpolate(pos, 0x69000, 0x78000, 0x2000, 0x1000);
    SetControlVisibility(self + 0x2abc, 1);
    *(int *)(self + 0x2b90) = self[0xd684] ? -scale : scale;
    *(int *)(self + 0x2b94) = self[0xd685] ? -scale : scale;
    SetWidgetSpritePriority(self + 0x2b84);
  } else {
    int scale = 0x1000;
    *(int *)(self + 0x2b90) = self[0xd684] ? -scale : scale;
    *(int *)(self + 0x2b94) = self[0xd685] ? -scale : scale;
    SetWidgetSpritePriority(self + 0x2b84);
  }
}
