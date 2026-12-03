typedef unsigned char u8;
struct Flags {
  u8 rest : 7, hidden : 1;
};
extern "C" {
extern u8 target_021a2d24[];
extern int target_021a2be0, target_021a2c60;
int target_0202da58(u8 *), target_021ec65c(u8 *), target_021ec6a8(u8 *),
    target_02040060(u8 *);
void target_0200ee2c(u8 *, int);
}

extern "C" void ov002_021ea33c_usa_RefreshEntryActionVisibility(u8 *scene) {
  u8 *data = target_021a2d24 + 0x3000;
  int available = data != 0;
  if (available)
    available = target_0202da58(data);
  if (available)
    available = target_021ec65c(scene);
  if (available)
    available = target_021ec6a8(scene);
  int loaded = 0;
  if (data && target_0202da58(data))
    loaded = 1;
  int valid = 0;
  if (data && target_0202da58(data) && target_021ec65c(scene))
    valid = 1;
  int empty = !target_02040060(scene + 0x18128);
  if (target_021a2be0 == 0) {
    target_0200ee2c(scene + 68652, 1);
    ((Flags *)(scene + 68684))->hidden = !(1);
  }
  target_0200ee2c(scene + 69020, available);
  ((Flags *)(scene + 69052))->hidden = !(available);
  target_0200ee2c(scene + 69388, loaded);
  ((Flags *)(scene + 69420))->hidden = !(loaded);
  if (target_021a2c60 == 2) {
    target_0200ee2c(scene + 67700, valid);
    ((Flags *)(scene + 67732))->hidden = !(valid);
  }
  if (target_021a2c60 == 1) {
    target_0200ee2c(scene + 67700, empty);
    ((Flags *)(scene + 67732))->hidden = !(empty);
  }
}
