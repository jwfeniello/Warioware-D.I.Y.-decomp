/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySceneVariantSound ov026_021e9a14_usa_PlaySceneVariantSound
#define ApplySpriteIfEnabled target_02005b84
#define IsSceneEnabled target_02039dbc
#define GetSceneVariantSoundFlag target_021e42cc
#define IsSceneVariantSoundEnabled target_021e428c
/* NAMES END */

typedef unsigned char u8;
extern "C" {
int IsSceneEnabled(), GetSceneVariantSoundFlag(u8 *), IsSceneVariantSoundEnabled(u8 *);
void ApplySpriteIfEnabled(u8 *, int);
}
extern "C" void PlaySceneVariantSound(u8 *scene) {
  if (!IsSceneEnabled())
    return;
  int variant = GetSceneVariantSoundFlag(scene);
  if (!IsSceneVariantSoundEnabled(scene))
    variant = 1;
  switch (*(int *)(scene + 0x43e58)) {
  case 2:
    ApplySpriteIfEnabled(scene + 0x411c8, variant ? 458 : 459);
    break;
  case 0:
    ApplySpriteIfEnabled(scene + 0x411c8, variant ? 466 : 467);
    break;
  case 1:
    ApplySpriteIfEnabled(scene + 0x411c8, variant ? 474 : 475);
    break;
  default:
    ApplySpriteIfEnabled(scene + 0x411c8, variant ? 458 : 459);
    break;
  }
}
