/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorPlaybackSpeed ov019_021e922c_usa_SetEditorPlaybackSpeed
#define SetEntryAnimation target_02011960
#define GetTouchHistoryEntry target_02005950
#define ClampInt_021e93b8 target_021e93b8
#define AnimatePromptTextFromTable target_02037cf8
#define PlaySoundEffect target_02005ba4
#define SetEditorPlaybackSpeedWidget target_021e9a38
#define SetPlaybackSpeedFields target_021e45fc
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct ButtonFlags {
  unsigned char unused : 6, selected : 1, rest : 1;
};
class PreviewPlayer {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void setSpeed(int);
};
extern "C" {
extern u8 target_020c97d8[], target_0220cd30[];
extern int target_022089c4[];
unsigned short *GetTouchHistoryEntry(u8 *, int);
void ClampInt_021e93b8(int *, int, int), AnimatePromptTextFromTable(u8 *, u8 *, int, int),
    PlaySoundEffect(u8 *, int), SetEditorPlaybackSpeedWidget(u8 *, int),
    SetEntryAnimation(u8 *, int, int), SetPlaybackSpeedFields(u8 *, int),
    ResetEditorIdleTimer(u8 *);
}

extern "C" void SetEditorPlaybackSpeed(u8 *editor,
                                                          u8 *button) {
  if (!((ButtonFlags *)(button + 33))->selected)
    return;
  unsigned short *touch = GetTouchHistoryEntry(target_020c97d8, button[30]);
  int previous = *(int *)(editor + 0x2b748);
  *(int *)(editor + 0x2b748) =
      (*touch - *(short *)(target_0220cd30 + 194)) / 12 + 1;
  ClampInt_021e93b8((int *)(editor + 0x2b748), 0, 2);
  if (*(int *)(editor + 0x2b748) != previous) {
    AnimatePromptTextFromTable(editor, button, *(int *)(editor + 0x2b748), 0);
    PlaySoundEffect(editor + 0x29d8,
                    *(int *)(editor + 0x2b748) > previous ? 216 : 215);
  }
  SetEditorPlaybackSpeedWidget(editor, 1);
  for (int i = 4; i <= 6; i++)
    SetEntryAnimation(editor + 0x56c0 + i * 368, 0,
                    i - 4 == *(int *)(editor + 0x2b748));
  SetPlaybackSpeedFields(editor + 0x2b99c,
                  target_022089c4[*(int *)(editor + 0x2b748)]);
  ((PreviewPlayer *)(editor + 0x5db80))
      ->setSpeed(target_022089c4[*(int *)(editor + 0x2b748)]);
  SetEntryAnimation(editor + 0x68d8, 0, *(int *)(editor + 0x2b748) * 2);
  if (editor[0x2b9c1])
    *(int *)(editor + 0x69cc) = 0;
  ResetEditorIdleTimer(editor);
}
