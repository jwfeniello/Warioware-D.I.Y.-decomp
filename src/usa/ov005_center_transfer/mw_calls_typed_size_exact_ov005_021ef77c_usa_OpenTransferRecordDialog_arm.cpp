/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferRecordDialog ov005_021ef77c_usa_OpenTransferRecordDialog
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetTransferPromptEnabled target_02201bec
#define ConfigureTransferSelectionBindings target_021f9d50
#define SetTransferDialogText target_021fc71c
/* NAMES END */
typedef unsigned char u8;
struct Parent {
  int entry;
};
typedef void (Parent::*Callback)();
struct Derived : Parent {};
typedef void (Derived::*Callback2)();
extern "C" {
extern Callback gNoCallback, target_02205fa0[];
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetTransferPromptEnabled(u8 *, int, int),
    ConfigureTransferSelectionBindings(u8 *, int, int, int, int, Callback, Callback, Callback,
                    Callback, Callback2),
    SetTransferDialogText(u8 *, int, int);
}

extern "C" void OpenTransferRecordDialog(u8 *s, int mode,
                                                            int b, int c) {
  SetTransferPromptEnabled(s, 1, 1);
  ConfigureTransferSelectionBindings(s, 0, mode, b, c, target_02205fa0[94], gNoCallback, gNoCallback, gNoCallback, gNoCallback);
  SetTransferDialogText(s, GetMessageString(gMessageBank, 0x70001), 0);
}
