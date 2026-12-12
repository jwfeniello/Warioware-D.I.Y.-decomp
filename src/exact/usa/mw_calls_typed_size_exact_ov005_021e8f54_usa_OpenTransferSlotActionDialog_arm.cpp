/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferSlotActionDialog ov005_021e8f54_usa_OpenTransferSlotActionDialog
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ResetTransferPromptFields target_021fff00
#define ConfigureTransferSelectionBindings target_021f9d50
#define SetTransferDialogText target_021fc71c
#define SetControlVisibility target_0200ea20
#define SetTransferSelectionControlVisibility target_02201cac
/* NAMES END */
typedef unsigned char u8;
struct Scene;
typedef void (Scene::*CB)();
extern "C" {
extern int target_021a2b80;
extern CB target_02205fa0[];
extern CB gNoCallback;

extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ResetTransferPromptFields(u8 *),
    ConfigureTransferSelectionBindings(u8 *, int, int, int, int, CB, CB, CB, CB, CB),
    SetTransferDialogText(u8 *, int, int), SetControlVisibility(u8 *, int),
    SetTransferSelectionControlVisibility(u8 *, int, int);
}

extern "C" void OpenTransferSlotActionDialog(u8 *s, int mode,
                                                                int b, int c) {
  ResetTransferPromptFields(s);
  target_021a2b80 = *(int *)(s + 0x25b8);
  CB n = gNoCallback;
  ConfigureTransferSelectionBindings(s, 0, mode, b, c, target_02205fa0[139], target_02205fa0[140],
                  n, n, *(volatile CB *)&gNoCallback);
  if (mode)
    SetTransferDialogText(s, GetMessageString(gMessageBank, 0x70034), 0);
  else {
    SetControlVisibility(s + 0x45b4, 0);
    SetTransferSelectionControlVisibility(s, 0, 1);
  }
}
