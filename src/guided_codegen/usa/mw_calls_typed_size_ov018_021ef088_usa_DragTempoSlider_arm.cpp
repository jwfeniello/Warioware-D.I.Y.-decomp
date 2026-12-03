typedef unsigned char u8;
extern "C" {
extern u8 target_020c97d8[], *target_021a2c1c;
unsigned short *target_020059b4(u8 *);
int target_021f78a0(u8 *);
void target_02005ba4(u8 *, int), target_02011960(u8 *, int, int),
    target_021f38f0(u8 *), target_021f374c(u8 *), target_021f3698(u8 *);
}

extern "C" void ov018_021ef088_usa_DragTempoSlider(u8 *s, u8 *w) {
  int touch = target_020059b4(target_020c97d8)[0];
  int x = *(int *)(s + 0x1c5d4) + touch - *(int *)(s + 0x1c5d8);
  if (x > 243)
    x = 243;
  if (x < 171)
    x = 171;
  *(short *)(w + 20) = x;
  int tempo;
  if (x < 207) {
    int dx = 207 - x;
    dx -= 3;
    tempo = 5;
    while (tempo > 0) {
      if (dx < 6)
        break;
      dx -= 6;
      --tempo;
    }
    if (tempo < 0)
      tempo = 0;
  } else {
    int dx = x - 207;
    tempo = 6;
    while (tempo < 18) {
      if (dx < 3)
        break;
      dx -= 3;
      ++tempo;
    }
    if (tempo > 18)
      tempo = 18;
  }
  *(int *)(s + 0x1c5dc) = x;
  if (tempo != target_021a2c1c[1])
    target_02005ba4(s + 0x25a0, 58);
  target_021a2c1c[1] = tempo;
  target_02011960(s + 0xd454, 0, (u8)tempo);
  int t = target_021f78a0(s);
  int bpm;
  if (t == -1)
    bpm = 120;
  else
    bpm = t * 10 + 60;
  *(int *)(s + 0x1c5ec) = bpm;
  target_021f38f0(s);
  target_021f374c(s);
  target_021f3698(s);
}
