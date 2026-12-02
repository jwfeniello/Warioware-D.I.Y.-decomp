typedef unsigned char u8;
extern "C" {
int target_020011ec(const u8 *);
void target_0200b544(const u8 **);
void *target_020ab4f0(void *, const void *, unsigned);
}

extern "C" int main_0200b618_usa_HasTextMarker(const u8 *p, int tag) {
  while (*p) {
    if (*p == 26) {
      int length = (signed char)p[1];
      switch (p[2]) {
      case 254:
        if (p[3] == tag)
          return 1;
        break;
      }
      p += length;
    } else
      p += target_020011ec(p);
  }
  return 0;
}
