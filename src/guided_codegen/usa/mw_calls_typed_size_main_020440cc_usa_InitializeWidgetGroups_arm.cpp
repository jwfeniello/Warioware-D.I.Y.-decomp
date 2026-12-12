/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeWidgetGroups main_020440cc_usa_InitializeWidgetGroups
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define InitWidgetGroupCanvas target_0204436c
#define LinearInterpolate target_0200c4b8
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void setup(u8 *, u8 *);
};
extern "C" {
extern u8 target_020b8118[], target_020b8158[], target_020b8198[],
    target_020b81d8[], target_020b8218[], target_020b8258[], target_020b82d8[];
void SetControlVisibility(u8 *, int), SetSpriteAnimParams(u8 *, int, int, int),
    InitWidgetGroupCanvas(u8 *);
int LinearInterpolate(int, int, int, int, int);
}

extern "C" void InitializeWidgetGroups(u8 *s, int tiles,
                                                         int palette,
                                                         int bank) {
  *(short *)(s + 0x1bc) = 0;
  *(short *)(s + 0x1be) = 0;
  SetControlVisibility(s + 0x1a8, 0);
  *(u8 **)(s + 0x200) = s;
  SetSpriteAnimParams(s + 640, tiles, palette, bank);
  ((Widget *)(s + 640))->setup(target_020b8118, s);
  SetControlVisibility(s + 640, 0);
  s[0x33c] = 0;
  SetSpriteAnimParams(s + 1008, tiles, palette, bank);
  ((Widget *)(s + 1008))->setup(target_020b8158, s);
  SetControlVisibility(s + 1008, 0);
  s[0x4ac] = 1;
  int y = LinearInterpolate(0, -80, 74, -3, 9);
  *(short *)(s + 0x574) = 0;
  *(short *)(s + 0x576) = y;
  *(u8 **)(s + 0x5b8) = s;
  SetSpriteAnimParams(s + 1592, tiles, palette, bank);
  ((Widget *)(s + 1592))->setup(target_020b8198, s);
  SetControlVisibility(s + 1592, 0);
  SetSpriteAnimParams(s + 1960, tiles, palette, bank);
  ((Widget *)(s + 1960))->setup(target_020b81d8, s);
  SetControlVisibility(s + 1960, 0);
  SetSpriteAnimParams(s + 2328, tiles, palette, bank);
  ((Widget *)(s + 2328))->setup(target_020b8218, s);
  SetControlVisibility(s + 2328, 0);
  *(u8 **)(s + 0xae0) = s;
  SetControlVisibility(s + 0xa88, 0);
  for (int i = 0; i < 2; ++i) {
    u8 *widget = s + 2912 + i * 0x170;
    SetSpriteAnimParams(widget, tiles, palette, bank);
    ((Widget *)widget)->setup(target_020b8258 + i * 64, s);
  }
  *(short *)(s + 0xe54) = 0;
  *(short *)(s + 0xe56) = 0;
  *(u8 **)(s + 0xe98) = s;
  SetControlVisibility(s + 0xe40, 0);
  for (int i = 0; i < 3; ++i) {
    u8 *widget = s + 3864 + i * 0x170;
    SetSpriteAnimParams(widget, tiles, palette, bank);
    ((Widget *)widget)->setup(target_020b82d8 + i * 64, s);
  }
  InitWidgetGroupCanvas(s);
}
