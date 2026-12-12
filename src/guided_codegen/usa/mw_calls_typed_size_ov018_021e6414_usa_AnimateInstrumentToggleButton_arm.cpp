/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateInstrumentToggleButton ov018_021e6414_usa_AnimateInstrumentToggleButton
#define StartWidgetMotion target_0200d78c
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
#define PlaySoundEffect target_02005ba4
#define UpdateAnimationTimer target_0200d814
#define DynamicCast target_020b6384
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action target_02207820[];
extern u8 target_020c0544[], target_020c0588[];
u8 *DynamicCast(u8 *, u8 *, u8 *, int);
void PlaySoundEffect(u8 *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotion(u8 *, int, int, int, int, int, int),
    AnimatePromptTextFromTable(u8 *, u8 *, int, int);
u8 *GetArrayElement16(u8 *, int);
int SumAnimFrameDurations(u8 *);
}

extern "C" void AnimateInstrumentToggleButton(u8 *scene,
                                                                 u8 *control) {
  int firstDuration;
  int totalDuration;
  u8 *button;
  button = control;
  if (button)
    button = DynamicCast(control, target_020c0544, target_020c0588, -1);
  if (!scene[0x2b760]) {
    PlaySoundEffect(scene + 0x2347c, 3);
    u16 firstFrameCount =
        SumAnimFrameDurations(GetArrayElement16(*(u8 **)(scene + 0x24d4), 180));
    button[44] &= ~1;
    UpdateAnimationTimer(button + 36);
    StartWidgetMotion(button + 36, 0, 180, 0, 0, 0, 1);
    StartWidgetMotion(button + 36, (u16)firstFrameCount, 174, 0, 0, 0, 9);
    *(Binding *)(button + 164) = static_cast<Binding>(target_02207820[34]);
    AnimatePromptTextFromTable(scene, control, 0, 0);
  } else if (!scene[0x2b761]) {
    scene[0x2b761] = 1;
    firstDuration =
        SumAnimFrameDurations(GetArrayElement16(*(u8 **)(scene + 0x24d4), 178));
    totalDuration =
        firstDuration +
        SumAnimFrameDurations(GetArrayElement16(*(u8 **)(scene + 0x24d4), 177));
    button[44] &= ~1;
    UpdateAnimationTimer(button + 36);
    StartWidgetMotion(button + 36, 0, 178, 0, 0, 0, 1);
    StartWidgetMotion(button + 36, (u16)firstDuration, 177, 0, 0, 0, 9);
    StartWidgetMotion(button + 36, (u16)totalDuration, -1, 0, 0, 0, 9);
    *(Binding *)(button + 164) = static_cast<Binding>(target_02207820[33]);
    PlaySoundEffect(scene + 0x2347c, 17);
  } else {
    scene[0x2b761] = 0;
    int firstFrameCount =
        SumAnimFrameDurations(GetArrayElement16(*(u8 **)(scene + 0x24d4), 179));
    int endFrame =
        firstFrameCount +
        SumAnimFrameDurations(GetArrayElement16(*(u8 **)(scene + 0x24d4), 176));
    button[44] &= ~1;
    UpdateAnimationTimer(button + 36);
    StartWidgetMotion(button + 36, 0, 179, 0, 0, 0, 1);
    StartWidgetMotion(button + 36, (u16)firstFrameCount, 176, 0, 0, 0, 9);
    StartWidgetMotion(button + 36, (u16)endFrame, -1, 0, 0, 0, 9);
    *(Binding *)(button + 164) = static_cast<Binding>(target_02207820[32]);
    PlaySoundEffect(scene + 0x2347c, 18);
  }
  scene[88] |= 128;
}
