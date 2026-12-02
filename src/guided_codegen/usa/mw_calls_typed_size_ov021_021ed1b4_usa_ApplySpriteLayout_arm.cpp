
typedef unsigned char u8;
extern "C" {
struct Layout {
  short x, y, frame;
};
extern Layout *target_021ed870[];
void target_0200aa2c(u8 *, short), target_021e9458(u8 *, short, short);
}
extern "C" void ov021_021ed1b4_usa_ApplySpriteLayout(u8 *scene, int index) {
  if (index < 0)
    index = 0;
  if (index >= 8)
    index = 7;
  Layout *layout = target_021ed870[index];
  for (int i = 0; i < 10; ++i) {
    Layout *entry = layout + i;
    u8 *sprite = scene + 0x450d8 + i * 0x170;
    target_0200aa2c(sprite + 0xc8, entry->frame);
    target_021e9458(sprite, entry->x, entry->y);
  }
}
