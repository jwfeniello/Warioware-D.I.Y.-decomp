typedef unsigned char u8;
extern "C" {
extern const short target_0220ad1c[];
void target_0200aa2c(u8 *, int), target_0200ea20(u8 *, int),
    target_0200f084(u8 *, short, short, int, int);
}

extern "C" {
extern u8 *target_021a2c1c, target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02039814(u8 *, int), target_021f46b4(u8 *);
}

extern "C" void target_0203984c(u8*);


extern "C" void ov018_021f2d5c_usa_RefreshSoundColumnPreview(u8 *s) {
  
  int same;
  int i;
  u8 *buf;
  int count;
  target_0203984c(s);if(*(int*)(s+0x209ec)!=4)target_02039814(s,target_0200c3cc(target_021a2760,0x130042));else target_02039814(s,target_0200c3cc(target_021a2760,0x130043));
  s[0x1c5d0] = 0;
  s[0x1c5d3] = 0;
  target_0200aa2c(s + 0xddbc, 174);
  *(short *)(s + 0xdd0a) = 110;
  target_0200ea20(s + 0xad5c, 0);
  short y = target_0220ad1c[34], x = target_0220ad1c[33];
  target_0200f084(s + 0xabec, x, y + 32, 8, 4);
  target_0200f084(s + 0xb114, x, y, 8, 4);
  same = 1;
  buf = target_021a2c1c;
  count = buf[6];
  i = 0;
  for (; i < count; i++) {
    int col = *(int *)(s + 0x209ec);
    if (*((u8 *)(col + (int)(buf + i * 276)) + 273) != (s + i)[0x20a00]) {
      same = 0;
      break;
    }
  }
  if (!same)
    target_021f46b4(s);
}

