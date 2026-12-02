typedef unsigned char u8;
struct Slot {
  void *first, *second;
  int other[2];
};
struct Scene {
  u8 pad[0x24c8];
  struct Slot slots[6];
};
extern void target_0200274c(void *);
void ov005_021e3e18_usa_ClearSceneSlots(struct Scene *arg) {
  int i;
  struct Scene *scene = arg;
  for (i = 0; i < 6; i++) {
    if (scene->slots[i].first) {
      target_0200274c(scene->slots[i].first);
      scene->slots[i].first = 0;
    }
    if (scene->slots[i].second) {
      target_0200274c(scene->slots[i].second);
      scene->slots[i].second = 0;
    }
  }
}
