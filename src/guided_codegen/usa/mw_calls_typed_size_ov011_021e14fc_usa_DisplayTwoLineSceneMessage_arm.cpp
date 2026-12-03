typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[];
char *target_0200c3cc(u8 *, int), *target_020ab428(char *, const char *);
int target_020011ec(const char *);
void target_0200ea20(u8 *, int),
    target_020123a0(u8 *, int, int, int, int, int, int, int, int, char *, int,
                    u8 *, int, int, int);
}

extern "C" void ov011_021e14fc_usa_DisplayTwoLineSceneMessage(u8 *s, int id) {
  char first[256], second[256];
  char *text = target_0200c3cc(target_021a2760, id);
  target_020ab428(first, text);
  second[0] = 0;
  int pos = 0;
  for (;;) {
    if (!*text)
      break;
    if (*text == 10) {
      first[pos] = 0;
      target_020ab428(second, text + 1);
    }
    pos += target_020011ec(text);
    text += target_020011ec(text);
  }
  target_020123a0(s + 0x14790, *(int *)(s + 0x24d0), 0, 50, 6, 0, 32, 16, 16,
                  first, 0, s + 0x24dc, 12, 2, 2);
  target_0200ea20(s + 0x14790, 1);
  s[0x14949] = 1;
  if (!second[0]) {
    *(short *)(s + 0x147a4) = 128;
    *(short *)(s + 0x147a6) = 93;
    target_0200ea20(s + 0x1486c, 0);
    s[0x1494a] = 0;
  } else {
    *(short *)(s + 0x147a4) = 128;
    *(short *)(s + 0x147a6) = 80;
    target_020123a0(s + 0x1486c, *(int *)(s + 0x24d0), 0, 70, 6, 0, 32, 16, 16,
                    second, 0, s + 0x24dc, 12, 2, 2);
    *(short *)(s + 0x14880) = 128;
    *(short *)(s + 0x14882) = 106;
    target_0200ea20(s + 0x1486c, 1);
    s[0x1494a] = 1;
  }
}
