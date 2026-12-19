/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnRoundStart ov022_021e99a4_usa_ResetSceneSprites
#define SetControlVisibility target_0200ea20
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
#define SetPlayMusicTempo target_021e41c4
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern int gPlayTempo, gPlayMaxLives;
void SetControlVisibility(u8 *, int), SetPlayMusicTempo(u8 *);
}
extern "C" void JimmyTStage_OnRoundStart(u8 *scene) {
  for (int i = 0; i < 3; i++)
    SetControlVisibility(scene + 0x42d34 + i * 0x170, 1);
  for (int i = 0; i < 4; i++) {
    u8 *sprite = scene + 0x43184 + i * 0x170;
    *(int *)(sprite + 0xfc) = (gPlayTempo << 12) / 120;
    SetControlVisibility(sprite, 0);
  }
  for (int i = 0; i < gPlayMaxLives; i++)
    SetControlVisibility(scene + 0x43184 + i * 0x170, 1);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(scene + 0x43744 + i * 0x170, 0);
  SetControlVisibility(scene + 0x43d04, 0);
  SetControlVisibility(scene + 0x43e74, 0);
  SetPlayMusicTempo(scene);
  if (scene[0x43fe4])
    scene[0x43fe4] = 0;
  else
    scene[0x43fe4] = 1;
}
