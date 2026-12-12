/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPendingMenuNotification ov002_021e77a8_usa_ShowPendingMenuNotification
#define SetMenuMessageTextExpanded target_02043ae4
#define IsMenuStateIdle target_02034e88
#define GetMessageString target_0200c3cc
#define DrawTopFiveRankedMenuEntries target_021e78b4
#define SetRecordFlagBit target_021dfe10
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char refresh : 1, ready : 1, pad : 6;
};
extern "C" {
extern u8 target_021cc990[], target_021a2760[], target_021a4d24[],
    target_021a2d24[], target_021a57a6[];
void DrawTopFiveRankedMenuEntries(u8 *), SetMenuMessageTextExpanded(u8 *, u8 *),
    SetRecordFlagBit(u8 *, int, int);
int IsMenuStateIdle(u8 *);
u8 *GetMessageString(u8 *, int);
}
struct Menu {
  u8 prefix[0x2dc52];
  Flags flags;
};

extern "C" void ShowPendingMenuNotification(u8 *scene) {
  if (((Flags *)(scene + 0x2dc52))->refresh &&
      ((Flags *)(scene + 0x2dc52))->ready) {
    ((Flags *)(scene + 0x2dc52))->refresh = 0;
    DrawTopFiveRankedMenuEntries(scene);
    if (IsMenuStateIdle(target_021cc990))
      SetMenuMessageTextExpanded(scene + 0x23e8,
                      GetMessageString(target_021a2760, 0x5003d));
    return;
  }
  {
    int i = 2;
    int bits = *(int *)(target_021a4d24 + 0xb2c);
    int one = 1;
    for (; i <= 8; i++) {
      if (bits & (one << i)) {
        int idx = i - 2;
        SetRecordFlagBit(target_021a2d24, i, 0);
        if (i <= 6 && !target_021a57a6[idx])
          target_021a57a6[idx] = 1;
        if (IsMenuStateIdle(target_021cc990))
          SetMenuMessageTextExpanded(scene + 0x23e8,
                          GetMessageString(target_021a2760, idx + 0x5003e));
        return;
      }
    }
  }
}
