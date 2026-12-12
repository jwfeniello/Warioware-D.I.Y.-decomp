/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectInstrumentPlaybackTab ov018_021e54a0_usa_SelectInstrumentPlaybackTab
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define InitTempoTiming target_020346e8
#define CopyTilemapRectangle target_0200906c
#define UpdatePlayheadSprites target_021eb160
#define SetMasterVolume target_0200620c
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define StartSoundStreamIfInactive target_020183a4
#define MuteSoundChannels target_021ebda8
#define StopSoundStreamIfActive target_020183dc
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

extern "C" void SelectInstrumentPlaybackTab(u8 *s,
                                                               u8 *widget) {
  s32 tempo;
  s32 modeFlag;
  s8 active;

  ActivateButtonAndPlaySound(s, widget, 0U, 1, 0);
  AnimatePromptTextFromTable(s, widget, 0, 0);
  *(Binding *)(widget + 0x6C) = static_cast<Binding>(target_02207820[106]);
  *(s32 *)(s + 0x2B740) = 1;
  if (*(s16 *)(s + 0x26C2) == 3) {
    CopyTrackSettingsFromEditor(s);
    PlaySoundEditorOpenCloseSound(s);
    SetControlVisibility(s + 0x1A774, 1);
    SetControlVisibility(s + 0x1A84C, 1);
    SetEntryAnimation(s + 0x1A9BC, 0, 0);
    *(s32 *)(s + 0x1AAB0) = 1;
    SetControlVisibility(s + 0x1AC04, 1);
    tempo = target_020c0b60;
    if (tempo == -1) {
      tempo = 6;
    }
    *(s32 *)(s + 0x1AAB8) =
        _s32_div_f(((tempo * 0xA) + 0x3C) << 0xC, 0x78);
    CopyTilemapRectangle(target_021a0ad0, 3, 1, 0x18U, 0x13U, s + 0x25C4, 3, 1);
    SetControlVisibility(s + 0x1A3BC, 0);
    *(Binding *)(widget + 0x5C) = target_020bfc00;
    *(Binding *)(s + 0x94) = target_020bfc00;
  }
  *(u8 *)(s + 0x6520) = (u8)(*(u8 *)(s + 0x6520) & ~4);
  if (*(s16 *)(s + 0x26C2) == 3) {
    modeFlag = 6;
  } else if (target_021a2c40 == 1) {
    modeFlag = 3;
  } else {
    modeFlag = 0;
  }
  SetEntryAnimation(s + 0x64F4, 0, modeFlag + 1);
  SetControlVisibility(s + 0x5E5C, 1);
  SetControlVisibility(s + 0xA884, 1);
  UpdatePlayheadSprites(s);
  *(s32 *)(s + 0x65F0) = 0x2000;
  *(s32 *)(s + 0x6760) = 0x2000;
  if (*(s16 *)(s + 0x26C2) == 3) {
    InitTempoTiming(s + 0x2BE4C, -0x14);
    StartSoundStreamIfInactive(s + 0x2BF78);
    SetMasterVolume(target_020ca010, 0x32, 1);
    *(u8 *)(target_021a2b3c + 5) = (u8)(*(u8 *)(target_021a2b3c + 5) | 0x20);
  }
  if (*(s32 *)(s + 0x2B740) != 1) {
    active = 1;
  } else {
    active = 0;
  }
  *(s8 *)(s + 0x2B72A) = active;
}
