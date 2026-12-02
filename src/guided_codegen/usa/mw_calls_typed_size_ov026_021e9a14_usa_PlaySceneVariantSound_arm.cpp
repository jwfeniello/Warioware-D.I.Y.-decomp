
typedef unsigned char u8;
extern "C" {
int target_02039dbc(), target_021e42cc(u8 *), target_021e428c(u8 *);
void target_02005b84(u8 *, int);
}
extern "C" void ov026_021e9a14_usa_PlaySceneVariantSound(u8 *scene) {
  if (!target_02039dbc())
    return;
  int variant = target_021e42cc(scene);
  if (!target_021e428c(scene))
    variant = 1;
  switch (*(int *)(scene + 0x43e58)) {
  case 2:
    target_02005b84(scene + 0x411c8, variant ? 458 : 459);
    break;
  case 0:
    target_02005b84(scene + 0x411c8, variant ? 466 : 467);
    break;
  case 1:
    target_02005b84(scene + 0x411c8, variant ? 474 : 475);
    break;
  default:
    target_02005b84(scene + 0x411c8, variant ? 458 : 459);
    break;
  }
}
