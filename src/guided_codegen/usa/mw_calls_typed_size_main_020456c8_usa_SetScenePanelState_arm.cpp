typedef unsigned char u8;
struct PanelBits {
  u8 a : 1, visible : 1, pad : 3, pending : 1, high : 2;
};
extern "C" {
void target_0200ea20(u8 *, int), target_02044bfc(u8 *), target_02045c58(u8 *),
    target_02045c94(u8 *), target_02045a5c(u8 *, int, int),
    target_0200da28(u8 *, int, int);
unsigned target_02042fa0(u8 *, int);
}

extern "C" int main_020456c8_usa_SetScenePanelState(u8 *panel, int state) {
  int done = 0;
  switch (state) {
  case 0:
    target_0200ea20(panel + 0x638, 0);
    target_02044bfc(panel);
    done = 1;
    break;
  case 1:
    target_0200ea20(panel + 0x638, 1);
    done = 1;
    target_02045c58(panel);
    target_02045c94(panel);
    break;
  case 2:
    ((PanelBits *)(panel + 0x1400))->pending = 0;
    ((PanelBits *)(panel + 0x1400))->visible = 1;
    target_0200ea20(panel + 0x638, 1);
    panel[0x13f2] =
        (target_02042fa0(*(u8 **)(panel + 0x1394) + *(int *)(panel + 0x13e4),
                         0) +
         51) >>
        3;
    if (panel[0x13f2] > 24)
      panel[0x13f2] = 24;
    if (panel[0x13f5]) {
      *(short *)(panel + 0x7bc) = 203;
      *(short *)(panel + 0x7be) = 104;
    } else {
      *(short *)(panel + 0x7bc) = 203 - ((24 - panel[0x13f2]) << 3);
      *(short *)(panel + 0x7be) = 104;
    }
    target_02045c58(panel);
    target_02045c94(panel);
    target_02045a5c(panel, panel[0x13f5], panel[0x13f1]);
    break;
  case 3:
    ((PanelBits *)(panel + 0x1400))->pending = 0;
    ((PanelBits *)(panel + 0x1400))->visible = 0;
    target_02044bfc(panel);
    panel[0x13f1] = 0;
    target_02045a5c(panel, panel[0x13f5], panel[0x13f1]);
    break;
  case 4:
    done = 1;
    target_0200da28(panel + 0x584, 4, 16);
    break;
  }
  return done;
}
