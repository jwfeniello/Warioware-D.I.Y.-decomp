typedef unsigned char u8;
typedef void (*Draw)(u8 *, int, int, int, int, int);
struct Positions {
  int x[3];
};
extern "C" {
extern const Positions target_022039d8;
void target_020b68d0(void *, int),
    target_021efc98(u8 *, int *, int *, int *, const char *),
    target_021debec(char *, unsigned, unsigned, unsigned, int, int),
    target_02201974(u8 *, const char *, int, int, int, int),
    target_01ff87cc(u8 *, int, int);
}

extern "C" void
ov005_021f0680_usa_DrawTransferTimeRemaining(u8 *s, const char *entry) {
  (*(Draw **)(s + 0x28c14))[2](s + 0x28c00, 0, 0, 56, 256, 16);
  if (entry) {
    int values[3];
    target_020b68d0(values, 12);
    target_021efc98(s, values, values + 1, values + 2, entry);
    Positions pos = target_022039d8;
    for (int i = 0; i < 3; i++) {
      char number[7];
      target_021debec(number, 7, values[i], 2, 1, 0);
      target_02201974(s, number, pos.x[i], 59, 0, 1);
    }
  }
  target_01ff87cc(s + 0x28bd8, 22, 32);
}
