
typedef unsigned char u8;
struct LayerStep {
  int end, layer1, layer2, layer3, layer4;
};
extern "C" {
extern LayerStep target_021efe58[];
void target_021ef100(u8 *, int), target_021ef200(u8 *, int),
    target_021ef180(u8 *, int), target_021ef2e0(u8 *, int),
    target_021ef5f8(u8 *, int);
}
extern "C" int ov024_021eeca4_usa_AdvanceSceneLayers(u8 *scene, int time) {
  int frame = time >> 12;
  for (int i = 0; i < 15; i++) {
    if (frame <= target_021efe58[i].end) {
      target_021ef100(scene, target_021efe58[i].layer1);
      target_021ef200(scene, target_021efe58[i].layer2);
      target_021ef180(scene, target_021efe58[i].layer3);
      target_021ef2e0(scene, target_021efe58[i].layer4);
      target_021ef5f8(scene, 1);
      break;
    }
  }
  return frame >= 240;
}
