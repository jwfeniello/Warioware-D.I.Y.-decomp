typedef unsigned char u8;
struct Part {
  u8 pad[0xe0];
  short y;
};
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
void target_02005ba4(void *, int), target_02005bb0(void *, int),
    target_0200ef44(void *, short, short);
}
struct Group {
  u8 pad[0x9900];
  Part parts[1];
};
struct Widget {
  u8 body[368];
};

extern "C" void ov007_021e1b84_usa_DragRecordScrollThumb(u8 *s) {
  int touch = target_020059b4(target_020c97d8)[1];
  int y = (*(int *)(s + 0x11f68)) + (touch - (*(int *)(s + 0x11f58)));
  int top = (*(int *)(s + 0x11f88)), range = (*(int *)(s + 0x11fac)),
      bottom = top + range;
  if (y < top)
    y = top;
  if (y > bottom)
    y = bottom;
  int old = (*(int *)(s + 0x11930));
  int ratio = ((y - top) << 12) / range;
  int pos = (*(int *)(s + 0x11938)) * ratio / 4096;
  (*(int *)(s + 0x1192c)) = pos;
  (*(int *)(s + 0x11930)) = pos;
  int offset = (*(int *)(s + 0x1192c));
  int index = *(int *)(s + (*(int *)(s + 0x11c40)) * 4 + 0x11c44);
  target_0200ef44(s + 0x872c, 124,
                  (index - offset / 16) * 16 + 90 - offset % 16);
  if (!s[0x19038]) {
    if (old == (*(int *)(s + 0x11930))) {
      target_02005bb0(s + 0xf350, 1);
      s[0x19038] = 1;
    }
  } else if (old != (*(int *)(s + 0x11930))) {
    target_02005ba4(s + 0xf350, 46);
    s[0x19038] = 0;
  }
  for (int i = 0; i < 9; i++)
    *(short *)(s + i * 368 + 0x99f2) = *(int *)(s + i * 4 + 0x11f88);
  (*(short *)(s + 0xa6e2)) = (*(short *)(s + 0x99f2)) - 2;
  (*(short *)(s + 0xa852)) = (*(short *)(s + 0xa572)) + 2;
  short delta = y - (*(int *)(s + 0x11f88));
  for (int i = 0; i < 9; i++)
    ((Group *)(s + i * 368 + 0x12))->parts[0].y =
        delta + ((Group *)(s + i * 368 + 0x12))->parts[0].y;
  (*(short *)(s + 0xa6e2)) += delta;
  (*(short *)(s + 0xa852)) += delta;
}
