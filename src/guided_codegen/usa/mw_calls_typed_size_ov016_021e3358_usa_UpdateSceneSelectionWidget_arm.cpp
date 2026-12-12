/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSelectionWidget ov016_021e3358_usa_UpdateSceneSelectionWidget
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveSpriteToObjectPos target_0200f144
#define SeekControlAnimationToEnd target_0200e360
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    SeekControlAnimationToEnd(u8 *), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
extern int target_021a2c90;
}
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};

extern "C" void UpdateSceneSelectionWidget(u8 *scene,
                                                              int selection) {
  if (target_021a2c90 == 2)
    selection = 0;
  (*(int *)(scene + 0xc6cc)) = selection;
  if (selection >= 0 && selection < 9) {
    bool shown = ((Flags *)(scene + 0x41d8))->shown != 0;
    SetControlVisibility((scene + 0x41b8), 1);
    MoveSpriteToObjectPos((scene + 0x41b8),
                    scene + 0x34c8 + (*(int *)(scene + 0xc6cc)) * 0x170, 8, 4);
    if (!shown)
      SeekControlAnimationToEnd((scene + 0x41b8));
    ActivateButtonAndPlaySound(scene, (scene + 0x41b8), target_021a2c90,
                    target_021a2c90 == 0 ? (*(int *)(scene + 0xc6cc)) : 0, 0);
    ActivateButtonAndPlaySound(scene, scene + 0x6068, target_021a2c90,
                    (*(int *)(scene + 0xc6cc)) % 8, 0);
  } else
    SetControlVisibility((scene + 0x41b8), 0);
}
