typedef unsigned char u8;
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
void target_02005ba4(void *, int);
}
union Callback {
  struct {
    int fn, adjust;
  };
  int words[2];
};
extern "C" {
extern Callback target_020bfc00;
void target_02011960(void *, int, int), target_02005bb0(void *, int);
}

struct Scroll {
  int previous, position, from, maximum, step;
};
struct ListScene {
  u8 pad[0x1192c];
  Scroll list;
};

extern "C" void ov007_021e1d68_usa_ReleaseRecordListDrag(u8 *s, u8 *w) {
  *(Callback *)(w + 0x74) = target_020bfc00;
  *(Callback *)(w + 0x5c) = target_020bfc00;
  *(int *)(s + 0x11964) = 0;
  int r = (*(int *)(s + 0x11930)) % 16;
  if (r < 7)
    (*(int *)(s + 0x11930)) -= r;
  else
    (*(int *)(s + 0x11930)) += 16 - r;
  *(int *)(s + 0x1193c) = 8;
  *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
  for (int i = 0; i < 9; i++)
    target_02011960(s + 0x51fc + (i + 50) * 368, 0, 0);
  target_02011960(s + 0xa6cc, 0, 0);
  target_02011960(s + 0xa83c, 0, 0);
  target_02005bb0(s + 0xf350, 8);
  target_02005ba4(s + 0xf350, 45);
}
