/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSelectedMenuMessage ov002_021e2c58_usa_ShowSelectedMenuMessage
#define gMessageBank target_021a2760
#define HasShopRecordInGroup target_021ec6f4
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 rest : 7, hidden : 1;
};
struct Messages {
  int ids[3][3];
};
extern "C" {
extern Messages target_021ed410;
extern int target_021a2c60, target_021a2c04, target_021a2be0;
extern u8 target_021cc990[], gMessageBank[];
int HasShopRecordInGroup(u8 *, int, int, int, int), IsTutorialScriptDone(u8 *),
    GetMessageString(u8 *, int);
void SetMenuMessageTextExpanded(u8 *, int);
}

extern "C" void ShowSelectedMenuMessage(u8 *scene) {
  if (((Flags *)(scene + 0x18148))->hidden || target_021a2c60 != 0)
    return;
  int type = target_021a2c04, mode = target_021a2be0;
  int msg = 0x50024 + type;
  if (!mode ||
      HasShopRecordInGroup(scene, type, mode, *(int *)(scene + 0x21ab4), 0)) {
    Messages messages = target_021ed410;
    msg = (messages.ids[target_021a2c04][target_021a2be0]);
    msg += *(int *)(scene + 0x21ab4);
  }
  if (IsTutorialScriptDone(target_021cc990))
    SetMenuMessageTextExpanded(scene + 0x23e8, GetMessageString(gMessageBank, msg));
}
