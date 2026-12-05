typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" {
int target_020b3f68(int, int);
int target_021f7940(u8 *);
void target_0200aa2c(void *, int);
void target_0200ea20(void *, int);
void target_021f706c(u8 *, int, int, int);
extern u8 *target_021a2c1c;
extern u8 target_020c94f4[];
extern const s16 target_021fef92[];
extern const s16 target_021fef9c[];
extern const int target_021fefdc[];
}

// Advance to the following page, wrapping to 0 past the last one.
#define WRAP_NEXT(v)                                                           \
  do {                                                                         \
    if (target_021f7940(s)) {                                                  \
      if (v > total && v >= target_021a2c1c[2])                                \
        v = 0;                                                                 \
    } else if (v >= target_021a2c1c[6]) {                                      \
      v = 0;                                                                   \
    }                                                                          \
  } while (0)

extern "C" void ov018_021f574c_usa_Function(u8 *s) {
  int pos = I32(s, 0x1c600);
  int page = target_020b3f68(pos, 0xf0000);
  int total = target_020b3f68(I32(s, 0x1c5f8), 0xf0000);
  int next = page + 1;
  WRAP_NEXT(next);
  int next2 = next + 1;
  WRAP_NEXT(next2);
  int prev = page - 1;
  if (target_021f7940(s)) {
    if (prev < 0)
      prev = target_021a2c1c[2] - 1;
    if (prev <= 0)
      prev = 0;
  } else {
    if (prev < 0)
      prev = target_021a2c1c[6] - 1;
  }
  int frac = target_020b3f68((pos - page * 0xf0000) * 0xc0, 0xf0000);
  int scroll = I16(s, 0xda28);
  I32(target_020c94f4, 0x1f4) = frac - scroll;
  I32(s, 0x20a4c) = page;
  I32(s, 0x20a50) = prev;
  I32(s, 0x20a54) = 0;
  I32(s, 0x20a58) = next;
  I32(s, 0x20a5c) = next2;
  I32(s, 0x20a60) = scroll - frac;
  int y = 0xf - I32(target_020c94f4, 0x1f4);
  int base;
  if (y <= 0x18) {
    base = page * 8;
  } else {
    base = prev * 8;
    y -= 0xc0;
  }
  while (y < 0x18) {
    base++;
    y += 0x18;
  }
  s16 marks[5];
  for (int k = 0; k < 5; k++)
    marks[k] = target_021fef92[k];
  for (int i = 0; i < 11; i++) {
    int rowY = i * 0x18 + y;
    for (int j = 0; j < 5; j++) {
      int idx = j * 11 + i;
      int col = i + base;
      int limit = target_021a2c1c[2];
      if (target_021f7940(s)) {
        if (total + 1 > limit)
          limit = total + 1;
      } else {
        limit = target_021a2c1c[6];
      }
      if (limit == 0)
        limit = 1;
      if (col >= (page + 1) * 8 && col >= limit * 8) {
        base = -i;
        col = i + base;
      }
      int bits = s[j * 0xc0 + col + 0x1c620];
      u8 *w = s + 0x13204 + idx * 0x170;
      if (bits) {
        target_0200aa2c(w + 0xc8, (s16)(bits + target_021fef9c[j]));
        target_0200ea20(w, 1);
      } else {
        target_0200ea20(w, 0);
      }
      I16(s, idx * 0x170 + 0x13218) = (s16)rowY;
      I16(s, idx * 0x170 + 0x1321a) = j * 0x14 + 0x46;
      w[0xde] = 1;
      for (int b = 0; b < 4; b++) {
        if (bits & (1 << b)) {
          if (b + col * 4 == I32(s, 0x1c5f0) && marks[j] == -1)
            marks[j] = target_021fefdc[b] + rowY;
        } else if (s[0x1c5d0]) {
          if (b + col * 4 == I32(s, 0x1c5f0) && I32(s, 0x1c5cc) == 1)
            s[0x1c5d3] = 1;
        }
      }
    }
  }
  int any = 0;
  for (int k = 0; k < 5; k++) {
    if ((s[(k + 0xb) * 0x170 + 0xceb4] >> 3) & 1)
      any = 1;
  }
  for (int k = 0; k < 5; k++)
    target_021f706c(s, k, marks[k], any);
}
