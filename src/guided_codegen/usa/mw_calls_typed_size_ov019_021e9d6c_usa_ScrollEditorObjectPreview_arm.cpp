typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[];
void target_02016854(u8 *, u8 *, int, int), target_022018bc(u8 *),
    target_01ffc2e4(u8 *, int), target_01ffd0e0(u8 *, int),
    target_01ffdcbc(u8 *, int, int, int), target_021f908c(u8 *);
}
struct WidgetState {
  unsigned char pad : 3, active : 1, rest : 4;
};

extern "C" void ov019_021e9d6c_usa_ScrollEditorObjectPreview(u8 *editor,
                                                             u8 *widget) {
  *(int *)(target_020c94f4 + 476) =
      0 - (*(short *)(widget + 20) + *(short *)(widget + 56));
  *(int *)(target_020c94f4 + 480) =
      0 - (*(short *)(widget + 22) + *(short *)(widget + 58));
  *(int *)(target_020c94f4 + 500) =
      0 - (*(short *)(widget + 20) + *(short *)(widget + 56));
  *(int *)(target_020c94f4 + 504) =
      -24 - (*(short *)(widget + 22) + *(short *)(widget + 58));
  switch ((*(int *)(editor + 177968))) {
  case 9:
  case 22:
  case 45:
  case 51:
    target_02016854(editor + 0x2b990, editor + 0x2b8f8, 55, 1);
    target_022018bc(editor);
    break;
  case 52:
    target_02016854(editor + 0x2b990, editor + 0x2b8f8, 39, 1);
    target_022018bc(editor);
    break;
  }
  int mode = (*(int *)(editor + 177968));
  if (mode == 22)
    return;
  int index = (*(int *)(editor + 178024));
  u8 *item = editor + 0x5ed20 + index * 280;
  if (!((WidgetState *)(item + 32))->active || editor[0x2b83e])
    return;
  switch (mode) {
  case 45:
  case 9:
    if (*(int *)(item + 12) >= 0x3c000)
      target_021f908c(editor);
    break;
  case 51:
  case 52:
    target_01ffc2e4(editor + 0x2b99c, index);
    target_01ffd0e0(editor + 0x2b99c, (*(int *)(editor + 178024)));
    target_01ffdcbc(editor + 0x2b99c, (*(int *)(editor + 178024)),
                    (*(int *)(editor + 178164)), 0);
    break;
  }
}
