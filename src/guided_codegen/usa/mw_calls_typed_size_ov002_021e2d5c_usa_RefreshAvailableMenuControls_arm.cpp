typedef unsigned char u8;
struct Flags {
  u8 other : 7, hidden : 1;
};
extern "C" {
extern u8 target_021a2d24[], target_021a5d24[];
extern int target_021a2be0, target_021a2c60;
int target_0202da58(u8 *);
void target_0200ee2c(u8 *, int), target_021ea33c(u8 *);
}

extern "C" void ov002_021e2d5c_usa_RefreshAvailableMenuControls(u8 *scene) {
  if (((Flags *)(scene + 0x18148))->hidden)
    return;
  scene[0x2dc52] |= 24;
  u8 *data = target_021a2d24 + 0x3000;
  if (!data || !target_0202da58(data)) {
    if (!target_021a2be0) {
      target_0200ee2c(scene + 0x10c2c, 1);
      scene[0x10c4c] &= ~128;
    }
    target_0200ee2c(scene + 0x10d9c, 0);
    target_0200ee2c(scene + 0x10f0c, 0);
    if (target_021a2c60 == 2)
      target_0200ee2c(scene + 0x10874, 0);
  } else
    target_021ea33c(scene);
}
