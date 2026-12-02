typedef unsigned char u8;
struct Resource {
  int data[3];
};
extern "C" {
extern Resource target_021a0a6c[];
extern u8 target_021edac8[], target_021eda88[], target_021ed7f0[],
    target_021ed8d4[];
int target_02039dbc(u8 *), target_02007eb0(int);
void target_02007a58(Resource *, u8 *, int),
    target_02007b0c(Resource *, u8 *, int), target_0200136c(u8 *),
    target_021ebe70(u8 *), target_02005b84(u8 *, int),
    target_020118bc(u8 *, int, int, int), target_0200aa2c(u8 *, int),
    target_0200ea20(u8 *, int), target_02010eb0(u8 *, u8 *),
    target_02005bb0(u8 *, int);
}
extern "C" void ov026_021eb064_usa_ApplySceneResources(u8 *state) {
  if (target_02039dbc(state)) {
    switch (*(int *)(state + 0x43e58)) {
    case 2:
      target_02005b84(state + 0x411c8, 0x1cd);
      break;
    case 0:
      target_02005b84(state + 0x411c8, 0x1d5);
      break;
    case 1:
      target_02005b84(state + 0x411c8, 0x1dd);
      break;
    default:
      target_02005b84(state + 0x411c8, 0x1cd);
      break;
    }
  }
  target_0200136c(target_021eda88);
  target_02007a58(&target_021a0a6c[target_02007eb0(20)], target_021edac8, 0);
  target_02007a58(&target_021a0a6c[target_02007eb0(36)], target_021edac8, 0);
  target_021ebe70(state);
}
