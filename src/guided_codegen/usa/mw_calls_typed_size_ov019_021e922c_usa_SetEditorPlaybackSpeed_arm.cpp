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
unsigned short *target_02005950(u8 *, int);
void target_021e93b8(int *, int, int), target_02037cf8(u8 *, u8 *, int, int),
    target_02005ba4(u8 *, int), target_021e9a38(u8 *, int),
    target_02011960(u8 *, int, int), target_021e45fc(u8 *, int),
    target_02039d3c(u8 *);
}

extern "C" void ov019_021e922c_usa_SetEditorPlaybackSpeed(u8 *editor,
                                                          u8 *button) {
  if (!((ButtonFlags *)(button + 33))->selected)
    return;
  unsigned short *touch = target_02005950(target_020c97d8, button[30]);
  int previous = *(int *)(editor + 0x2b748);
  *(int *)(editor + 0x2b748) =
      (*touch - *(short *)(target_0220cd30 + 194)) / 12 + 1;
  target_021e93b8((int *)(editor + 0x2b748), 0, 2);
  if (*(int *)(editor + 0x2b748) != previous) {
    target_02037cf8(editor, button, *(int *)(editor + 0x2b748), 0);
    target_02005ba4(editor + 0x29d8,
                    *(int *)(editor + 0x2b748) > previous ? 216 : 215);
  }
  target_021e9a38(editor, 1);
  for (int i = 4; i <= 6; i++)
    target_02011960(editor + 0x56c0 + i * 368, 0,
                    i - 4 == *(int *)(editor + 0x2b748));
  target_021e45fc(editor + 0x2b99c,
                  target_022089c4[*(int *)(editor + 0x2b748)]);
  ((PreviewPlayer *)(editor + 0x5db80))
      ->setSpeed(target_022089c4[*(int *)(editor + 0x2b748)]);
  target_02011960(editor + 0x68d8, 0, *(int *)(editor + 0x2b748) * 2);
  if (editor[0x2b9c1])
    *(int *)(editor + 0x69cc) = 0;
  target_02039d3c(editor);
}
