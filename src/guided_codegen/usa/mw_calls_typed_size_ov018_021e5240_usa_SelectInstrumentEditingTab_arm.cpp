/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectInstrumentEditingTab ov018_021e5240_usa_SelectInstrumentEditingTab
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define InitTempoTiming target_020346e8
#define CopyTilemapRectangle target_0200906c
#define UpdatePlayheadSprites target_021eb160
#define MuteSoundChannels target_021ebda8
#define StopSoundStreamIfActive target_020183dc
#define SetMasterVolume target_0200620c
#define _s32_div_f target_020b3f68
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define StartSoundStreamIfInactive target_020183a4
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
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
extern Binding target_020bfc00;
extern int target_021a2c40, target_020c0b60;
extern u8 target_021a0ad0[], target_020ca010[], target_021a2b3c[];
int _s32_div_f(int, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    AnimatePromptTextFromTable(u8 *, u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    InitTempoTiming(u8 *, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    SetControlVisibility(u8 *, int), UpdatePlayheadSprites(u8 *), MuteSoundChannels(u8 *),
    StopSoundStreamIfActive(u8 *), SetMasterVolume(u8 *, int, int),
    CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *), StartSoundStreamIfInactive(u8 *);
}

extern "C" void SelectInstrumentEditingTab(u8 *s,
                                                              u8 *widget) {
  s32 tempo;
  s32 selected;
  s32 tabImage;
  s32 index;
  s8 modeFlag;

  ActivateButtonAndPlaySound(s, widget, 0U, 1, 0);
  if (*(s16 *)(s + 0x26C2) == 3) {
    selected = 1;
  } else {
    selected = 0;
  }
  AnimatePromptTextFromTable(s, widget, selected, 0);
  SetEntryAnimation(s + 0x4644, 2, 0);
  *(Binding *)(s + 0x46B0) = static_cast<Binding>(target_02207820[109]);
  tempo = 0;
  *(s32 *)(s + 0x2B740) = 0;
  if (*(s16 *)(s + 0x26C2) == 3) {
    tempo = -0x14;
  }
  InitTempoTiming(s + 0x2BE4C, tempo);
  *(u8 *)(s + 0x2700) = (u8)((*(u8 *)(s + 0x2700) & ~1) | 1);
  *(u8 *)(s + 0x2874) = (u8)((*(u8 *)(s + 0x2874) & ~1) | 1);
  *(u8 *)(s + 0x29E8) = (u8)((*(u8 *)(s + 0x29E8) & ~1) | 1);
  if (*(s16 *)(s + 0x26C2) == 3) {
    CopyTilemapRectangle(target_021a0ad0, 3, 1, 0x18U, 0x13U, s + 0x25C4, 3, 1);
    SetControlVisibility(s + 0x1A3BC, 1);
    SetControlVisibility(s + 0x1A774, 0);
    SetControlVisibility(s + 0x1AB2C, 0);
  }
  if (*(s16 *)(s + 0x26C2) == 3) {
    tabImage = 6;
  } else if (target_021a2c40 == 1) {
    tabImage = 3;
  } else {
    tabImage = 0;
  }
  SetEntryAnimation(s + 0x64F4, 0, tabImage);
  *(u8 *)(s + 0x6520) = (u8)(*(u8 *)(s + 0x6520) | 4);
  SetControlVisibility(s + 0x5E5C, 0);
  SetControlVisibility(s + 0xA884, 0);
  UpdatePlayheadSprites(s);
  index = 0;
  *(s32 *)(s + 0x65F0) = 0x1000;
  do {
    SetControlVisibility((((index + 0x2C) * 0x170) + (s + 0x6214)), 0);
    index += 1;
  } while (index < 5);
  MuteSoundChannels(s);
  StopSoundStreamIfActive(s + 0x2BF78);
  SetMasterVolume(target_020ca010, 0x7F, 1);
  *(u8 *)(target_021a2b3c + 5) = (u8)(*(u8 *)(target_021a2b3c + 5) & ~0x20);
  if (*(s32 *)(s + 0x2B740) != 1) {
    modeFlag = 1;
  } else {
    modeFlag = 0;
  }
  *(s8 *)(s + 0x2B72A) = modeFlag;
}
