/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckMenuStorageNotifications ov004_021e3b8c_usa_CheckMenuStorageNotifications
#define GetSceneRecordProgress target_0202a4b4
#define CountMenuStorageEntries target_0202a29c
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define HasStorageNotification target_0202a328
#define UnlockNextEntryRow target_02029f7c
#define CountCompletedGroupsOfFour target_021e3e34
#define UnlockNextAlternateRow target_0202a0d0
#define AreAllSecondaryEntriesComplete target_0202a260
#define ReadMenuSlotStates target_021e375c
#define AreAllPrimaryEntriesComplete target_0202a224
#define GetMenuSlotNotificationState target_021e37e4
#define HideControlAndRefresh target_02045e50
#define SetMenuControlsVisibility target_020463c0
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSaveManagerHigh target_021cad24
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpMenuTransitionPanels target_021e27e0
#define ShowControlWithParams target_02012198
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowMenuTransitionMessage target_021e4cbc
#define GetSpriteShapeSizeIndex target_02007eb0
#define gTouchInput target_020c97d8
#define gEditLock target_021a2c24
#define RequestSceneMode target_02002298
#define LoadSaveRecordToBuffer target_0202be60
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveSpriteToObjectPos target_0200f144
#define SetupMenuSlotSprite target_021e5a4c
#define SetMenuSlotHalfword target_0202a434
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetMenuSlotValue target_021e7c00
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021eb480[];
extern u8 target_021f0db8[], gPalettes[], target_021f0e5c[],
    target_021f0e84[], gBgLayers[], target_021a2b73, target_021a2b5d,
    gSaveManager[], gSaveManagerHigh[];
void LoadTwoResources(u8 *), ReleaseWidgetBuffers(u8 *),
    LoadSceneResourceDefault(u8 *, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), SetWidgetListVisibility(u8 *, int),
    SetControlVisibility(u8 *, int), SetUpMenuTransitionPanels(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), CommitSaveWithWorkerSync(u8 *),
    ShowMenuTransitionMessage(u8 *, int);
int GetSpriteShapeSizeIndex(int), GetSceneRecordProgress(u8 *, int, int);
}
extern "C" {
extern u8 gTouchInput[], target_021a5d24[], target_021a4d24[];
extern short target_021a2b76;
extern int gEditLock;
void RequestSceneMode(u8 *, int), LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int),
    PlaySoundEffect(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetupMenuSlotSprite(u8 *, int, int),
    SetMenuSlotHalfword(u8 *, int, int, int), target_021e4764(u8 *, int);
short GetSceneSelectionIndex_021ea560(u8 *, int), GetSceneSelectionIndex_021ea4b8(u8 *, int),
    GetMenuSlotValue(u8 *);
}
extern "C" {
extern Callback gNoCallback;
extern short target_020c0b5a, target_021a2b7e;
int CountMenuStorageEntries(u8 *, int), HasStorageNotification(u8 *), UnlockNextEntryRow(u8 *),
    CountCompletedGroupsOfFour(u8 *), UnlockNextAlternateRow(u8 *), AreAllSecondaryEntriesComplete(u8 *);
void ReadMenuSlotStates(u8 *), AreAllPrimaryEntriesComplete(u8 *), GetMenuSlotNotificationState(u8 *),
    HideControlAndRefresh(u8 *), SetMenuControlsVisibility(u8 *, int, int, int);
}
#define MSG (*(int *)(s + 0x2b50))
#define STATE (*(int *)(s + 0x2c38))
#define FLAGS (*(int *)(save + 0x2b2c))

extern "C" void CheckMenuStorageNotifications(u8 *s,
                                                                 int mode) {
  u8 *save = gSaveManager;
  switch (mode) {
  case 0:
    if (s[0x2b48]) {
      if (!(FLAGS & 0x10000))
        MSG = 1;
      else if (!GetSceneRecordProgress(save, 1, 0) &&
               (unsigned)GetSceneRecordProgress(save, 0, 0) >= 7)
        MSG = 2;
      else if (!GetSceneRecordProgress(save, 2, 0) &&
               (unsigned)GetSceneRecordProgress(save, 1, 0) >= 2)
        MSG = 3;
    }
    break;
  case 2:
    if (CountMenuStorageEntries(save, 0))
      MSG = 4;
    else if (CountMenuStorageEntries(save, 1))
      MSG = 6;
    else if (CountMenuStorageEntries(save, 2))
      MSG = 7;
    else if (HasStorageNotification(save))
      MSG = 8;
    if (STATE == 2)
      MSG = 5;
    STATE = 0;
    break;
  case 1:
    if (UnlockNextEntryRow(save)) {
      short index = CountCompletedGroupsOfFour(s) * 4;
      target_020c0b5a = index;
      target_021a2b7e = index;
      MSG = 9;
      ReadMenuSlotStates(s);
    } else if (!(FLAGS & 512))
      AreAllPrimaryEntriesComplete(save);
    break;
  case 5:
    if (UnlockNextAlternateRow(save)) {
      MSG = 10;
      GetMenuSlotNotificationState(s);
    } else if (!(FLAGS & 1024) && AreAllSecondaryEntriesComplete(save))
      MSG = 11;
    break;
  }
  if (!MSG)
    return;
  HideControlAndRefresh(s + 0x3bb8);
  *(Parent **)(s + 0x3c10) = (Parent *)(Scene *)s;
  *(Callback *)(s + 0x3c6c) = gNoCallback;
  s[0x3c80] &= ~4;
  SetMenuControlsVisibility(s + 0x3bb8, 1, 16, -1);
  s[0x58] |= 128;
}
