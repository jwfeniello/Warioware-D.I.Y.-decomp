typedef unsigned char u8;
extern "C" {
int target_020011ec(const u8 *);
void target_0200b544(const u8 **);
void *target_020ab4f0(void *, const void *, unsigned);
}

extern "C" u8 *main_0200b574_usa_CopyTextUntilMarker(u8 *out, const u8 *p,
                                                     int tag) {
  u8 *start = out;
  *out = 0;
  while (*p) {
    if (*p == 26) {
      int len = (signed char)p[1];
      switch (p[2]) {
      case 254:
        if (p[3] == tag)
          return start;
        break;
      }
      target_020ab4f0(out, p, len);
      p += len;
      out += len;
      *out = 0;
    } else {
      int len = target_020011ec(p);
      target_020ab4f0(out, p, len);
      p += len;
      out += len;
      *out = 0;
    }
  }
  return start;
}
