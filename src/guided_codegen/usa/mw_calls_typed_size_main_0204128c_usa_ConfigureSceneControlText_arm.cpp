typedef unsigned char u8;
extern "C" {
extern signed char target_020b8038[];
extern u8 target_021a0a38[];
void target_02041be4(u8 *), target_02041808(u8 *, int, int, u8 *),
    target_020419f4(u8 *, void *, int, int, int),
    target_02041598(u8 *, void *, u8 *, int, int, int, int, int, int, int),
    target_0200ea20(void *, int), target_02011960(void *, int, int),
    target_020424a0(u8 *, void *, int);
int target_02042cfc(u8 *, u8 *), target_020406a0(int),
    target_0200b738(u8 *, int, u8 *);
}

extern "C" void main_0204128c_usa_ConfigureSceneControlText(u8 *control,
                                                            u8 *data) {
  if (!data)
    return;
  control[0x1d0] = data[0xa8] % 8;
  control[0x1d1] = data[0xa9] % 8;
  control[0x1d2] = data[0xa6] % 9;
  control[0x1d3] = data[0xa7] % 8;
  if (control[0x1d2] == 8) {
    control[0x1d0] = 8;
    control[0x1d1] = 8;
    control[0x1d3] = 8;
  }
  target_02041be4(control);
  switch (*(int *)(control + 0x1c8)) {
  case 0: {
    target_02041808(control, control[0x1d1],
                    target_020b8038[*(int *)(control + 0x1c8)], data);
    int count = target_02042cfc(control, data);
    int alternate = target_020406a0(control[0x1d1]) == 1;
    target_020419f4(control, control + 0x270, count, (u8)alternate, 1);
    break;
  }
  case 2: {
    int style = target_020406a0(control[0x1d0]);
    if (*(void **)(control + 0x224)) {
      data[0x5a] = 0;
      target_02041598(control, *(void **)(control + 0x224), data + 0x48, 8, 2,
                      style, 0, 0, 1, 0);
    }
    if (*(void **)(control + 0x228)) {
      target_0200ea20(*(void **)(control + 0x228), 1);
      target_02011960(*(void **)(control + 0x228), 0, style == 1);
      data[0x5a] = 0;
      int width = target_0200b738(target_021a0a38, 0, data + 0x48);
      target_020424a0(control, *(void **)(control + 0x228), 56 - width);
    }
    target_02041808(control, control[0x1d0],
                    target_020b8038[*(int *)(control + 0x1c8)], data);
    int count = target_02042cfc(control, data);
    int alternate = target_020406a0(control[0x1d0]) == 1;
    target_020419f4(control, control + 0x270, count, (u8)alternate, 1);
    break;
  }
  }
}
