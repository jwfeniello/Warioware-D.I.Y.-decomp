/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferModePrompt ov005_021e49f4_usa_OpenTransferModePrompt
#define SetTransferSlotEnabled target_0220185c
#define OpenMenuResultDialog target_021e4ba4
#define ShowTransferModePanelLayout target_021fa784
#define HideTransferPromptAndRestart target_021fbd50
/* NAMES END */
typedef unsigned char u8;
class Scene;
typedef void (Scene::*Callback)();
extern "C" {
extern Callback target_02205fa0[], target_02204fa0[];
void OpenMenuResultDialog(u8 *), ShowTransferModePanelLayout(u8 *, int),
    SetTransferSlotEnabled(u8 *, int, int, int),
    HideTransferPromptAndRestart(u8 *, int, Callback, int);
}

extern "C" void OpenTransferModePrompt(u8 *s) {
  Callback next = target_02205fa0[58];
  switch (*(int *)(s + 0x25e4)) {
  case 0:
    OpenMenuResultDialog(s);
    return;
  case 1:
    next = target_02205fa0[57];
    break;
  case 2:
    next = target_02204fa0[245];
    break;
  }
  ShowTransferModePanelLayout(s, 2);
  SetTransferSlotEnabled(s, 0, 0, 0);
  SetTransferSlotEnabled(s, 12, 0, 0);
  HideTransferPromptAndRestart(s, 0, next, 1);
}
