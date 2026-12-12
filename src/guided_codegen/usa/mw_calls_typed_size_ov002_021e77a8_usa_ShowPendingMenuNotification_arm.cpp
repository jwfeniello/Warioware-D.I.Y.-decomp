/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPendingMenuNotification ov002_021e77a8_usa_ShowPendingMenuNotification
#define gMessageBank target_021a2760
#define gSaveMenuEntryState target_021a57a6
#define SetMenuMessageTextExpanded target_02043ae4
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
#define gSaveManager target_021a2d24
#define DrawTopFiveRankedMenuEntries target_021e78b4
#define SetRecordFlagBit target_021dfe10
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char refresh : 1, ready : 1, pad : 6;
};
extern "C" {
extern u8 target_021cc990[], gMessageBank[], target_021a4d24[],
    gSaveManager[], gSaveMenuEntryState[];
void DrawTopFiveRankedMenuEntries(u8 *), SetMenuMessageTextExpanded(u8 *, u8 *),
    SetRecordFlagBit(u8 *, int, int);
int IsTutorialScriptDone(u8 *);
u8 *GetMessageString(u8 *, int);
}

extern "C" void ShowPendingMenuNotification(u8 *scene) {
  if (((Flags *)(scene + 0x2dc52))->refresh &&
      ((Flags *)(scene + 0x2dc52))->ready) {
    ((Flags *)(scene + 0x2dc52))->refresh = 0;
    DrawTopFiveRankedMenuEntries(scene);
    if (IsTutorialScriptDone(target_021cc990))
      SetMenuMessageTextExpanded(scene + 0x23e8,
                      GetMessageString(gMessageBank, 0x5003d));
    return;
  }
  {
    int i = 2;
    int bits = *(int *)(target_021a4d24 + 0xb2c);
    int one = 1;
    for (; i <= 8; i++) {
      if (bits & (one << i)) {
        int idx = i - 2;
        SetRecordFlagBit(gSaveManager, i, 0);
        if (i <= 6 && !gSaveMenuEntryState[idx])
          gSaveMenuEntryState[idx] = 1;
        if (IsTutorialScriptDone(target_021cc990))
          SetMenuMessageTextExpanded(scene + 0x23e8,
                          GetMessageString(gMessageBank, idx + 0x5003e));
        return;
      }
    }
  }
}
