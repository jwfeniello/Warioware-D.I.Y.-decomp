typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern u8 target_021a2760[];
void target_021ea214(u8 *), target_021eae58(u8 *, int),
    target_021eaeac(u8 *, int), target_02039814(u8 *, int),
    target_021e6f48(u8 *, int), target_021e973c(u8 *), target_021e9834(u8 *);
int target_0200c3cc(u8 *, int);
}
extern "C" {
extern u8 target_020c97d8[], target_021fb13c[];
unsigned short *target_02005950(u8 *, int);
short target_021e6d90(u8 *, int);
void target_021de4e0(int *, int, int),
    target_021eb994(u8 *, int, int, int, int, int),
    target_021ebb68(u8 *, int, int, int, int);
}

extern "C" void ov018_021e8f2c_usa_PlayTouchedKeyboardNote(u8 *s, u8 *w) {
  int id = w[30];
  short origin = *(short *)(w + 16);
  short dx = *target_02005950(target_020c97d8, id) - origin;
  short y = target_021e6d90(w, id);
  if (target_021a2c48 != 4) {
    int h = 76 - y;
    int note = h / 6;
    target_021de4e0(&note, 0, 24);
    if (target_021fb13c[note] >= 3 && dx >= 0) {
      if (h - note * 6 <= 3)
        --note;
      else
        ++note;
    }
    if (note != *(int *)(s + 0x2b75c)) {
      *(int *)(s + 0x2b75c) = note;
      target_021eb994(s, 16, target_021a2c48, note, 1, 1);
    }
  } else {
    int drum = (76 - y) / 11;
    target_021de4e0(&drum, 0, 13);
    if (drum != *(int *)(s + 0x2b75c)) {
      *(int *)(s + 0x2b75c) = drum;
      target_021ebb68(s, 16, drum, 1, 1);
    }
  }
}
