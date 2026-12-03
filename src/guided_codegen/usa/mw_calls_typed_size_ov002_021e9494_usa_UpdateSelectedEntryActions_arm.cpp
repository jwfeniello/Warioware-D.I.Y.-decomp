typedef unsigned char u8;
struct Flags {
  u8 low : 3, alternate : 1, other : 3, hidden : 1;
};
extern "C" {
extern int target_021a2cc4;
extern u8 target_021a2760[];
void target_0200ea20(u8 *, int), target_0200f144(u8 *, u8 *, int, int),
    target_02011960(u8 *, int, int), target_0200ee2c(u8 *, int),
    target_020176ac(u8 *, int), target_021e96a8(u8 *);
int target_021e97a4(u8 *, int), target_021de4e0(int),
    target_021ec6dc(u8 *, int), target_0200c3cc(u8 *, int);
}

extern "C" void ov002_021e9494_usa_UpdateSelectedEntryActions(u8 *scene,
                                                              int selection) {
  target_021a2cc4 = selection;
  if (selection >= 0 && selection < 22) {
    target_0200ea20(scene + 0xcfe4, 1);
    target_0200f144(scene + 0xcfe4, scene + 0xb044 + target_021a2cc4 * 368, 8,
                    4);
    int id = target_021a2cc4;
    int group = (id >= 0 && id <= 4) || (id >= 9 && id <= 13);
    target_02011960(scene + 0xcfe4, 0, !group);
    int active = target_021e97a4(scene, target_021a2cc4);
    if (active)
      active = !target_021de4e0(target_021a2cc4);
    int alt = ((Flags *)(scene + 0x2dc53))->alternate;
    if (alt)
      alt = target_021ec6dc(scene, target_021a2cc4) != -1;
    target_0200ee2c(scene + 0x10c2c, active);
    ((Flags *)(scene + 0x10c4c))->hidden = !active;
    target_0200ee2c(scene + 0x10d9c, alt);
    ((Flags *)(scene + 0x10dbc))->hidden = !alt;
    target_0200ee2c(scene + 0x10f0c, 1);
    ((Flags *)(scene + 0x10f2c))->hidden = 0;
    target_020176ac(scene + 0x22e4, target_0200c3cc(target_021a2760,
                                                    target_021a2cc4 + 0x60000));
  } else {
    target_0200ea20(scene + 0xcfe4, 0);
    target_0200ee2c(scene + 0x10f0c, 0);
    target_0200ee2c(scene + 0x10c2c, 0);
    target_0200ee2c(scene + 0x10d9c, 0);
  }
  target_021e96a8(scene);
}
