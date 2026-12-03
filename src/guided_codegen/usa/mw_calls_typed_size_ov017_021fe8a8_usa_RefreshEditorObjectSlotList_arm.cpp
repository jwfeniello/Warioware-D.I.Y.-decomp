typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64, target_021a2ba0;
int target_02030964(u8 *, int), target_02031458(u8 *, int, int),
    target_02031408(u8 *, int), target_02031200(u8 *, int, int);
unsigned short target_0203135c(u8 *);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *);
}
struct Flag {
  u8 low : 7, disabled : 1;
};
struct Widget {
  u8 pad[200], image[168];
};
extern "C" {
int target_020310a4(u8 *, int, int);
extern short target_022010ac[];
void target_0200aa2c(u8 *, short), target_0200e560(u8 *, short, short);
}

extern "C" void ov017_021fe8a8_usa_RefreshEditorObjectSlotList(u8 *scene) {
  target_0200ea20(scene + 0x7dd0, 0);
  for (int i = 0; i < 15; i++) {
    u8 *widget = scene + 0x6840 + i * 368;
    if (target_02030964(*(u8 **)(target_021cad24 + 0xb2c), i)) {
      if (target_021a2ba4 == i) {
        target_0200ef78(scene + 0x7dd0, widget);
        target_0200ea20(scene + 0x7dd0, 1);
      }
      target_02011960(widget, 0, 0);
      ((Flag *)(widget + 32))->disabled = (target_021a2c64 == i);
    } else {
      target_02011960(widget, 1, 0);
      widget[32] |= 128;
    }
  }
}
