typedef unsigned char u8;
struct Widget {
  u8 pad[200], image[156];
  unsigned short low : 10, priority : 2, high : 4;
  u8 tail[10];
};
struct Frame {
  int object, animation, frame;
  short x, y, w, h, px, py;
};
extern "C" {
extern u8 target_021cad24[];
extern int target_020c0b68;
Frame *target_021e1a2c(u8 *, int);
int target_021e19c0(u8 *, int), target_02030b08(u8 *, int);
void target_0200ea20(Widget *, int), target_0200aa2c(u8 *, short),
    target_021dedc4(Widget *, short, short),
    target_021e15c8(u8 *, u8 *, Frame *),
    target_0202fd88(u8 *, u8 *, int, int, int), target_020307e8(u8 *, int),
    target_021e13f8(u8 *), target_021e1088(u8 *), target_021e1954(u8 *),
    target_021e1860(u8 *, int), target_02005ba4(u8 *, int);
}

extern "C" void ov015_021e02a4_usa_ApplySelectedRuleFrame(u8 *s) {
  Frame *f = target_021e1a2c(s, target_020c0b68);
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  target_0202fd88(*owner, s + 0x24c8, f->object, f->animation, f->frame);
  target_020307e8(*owner, target_020c0b68);
  target_021e13f8(s);
  target_021e1088(s);
  target_021e1954(s);
  target_021e1860(s, target_020c0b68);
  target_02005ba4(s + 0x125ac, 36);
}
