/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_IsSessionIntroDone ov024_021eeca4_usa_AdvanceSceneLayers
#define SelectPrimaryResource target_021ef100
#define SetPrimarySceneVariant target_021ef200
#define SelectLowerBackgroundLayer target_021ef180
#define UpdateLowerBackgroundLayer target_021ef2e0
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
/* NAMES END */

typedef unsigned char u8;
struct LayerStep {
  int end, layer1, layer2, layer3, layer4;
};
extern "C" {
extern LayerStep target_021efe58[];
void SelectPrimaryResource(u8 *, int), SetPrimarySceneVariant(u8 *, int),
    SelectLowerBackgroundLayer(u8 *, int), UpdateLowerBackgroundLayer(u8 *, int),
    UpdateSceneScrollOffset_021ef5f8(u8 *, int);
}
extern "C" int OrbulonStage_IsSessionIntroDone(u8 *scene, int time) {
  int frame = time >> 12;
  for (int i = 0; i < 15; i++) {
    if (frame <= target_021efe58[i].end) {
      SelectPrimaryResource(scene, target_021efe58[i].layer1);
      SetPrimarySceneVariant(scene, target_021efe58[i].layer2);
      SelectLowerBackgroundLayer(scene, target_021efe58[i].layer3);
      UpdateLowerBackgroundLayer(scene, target_021efe58[i].layer4);
      UpdateSceneScrollOffset_021ef5f8(scene, 1);
      break;
    }
  }
  return frame >= 240;
}
