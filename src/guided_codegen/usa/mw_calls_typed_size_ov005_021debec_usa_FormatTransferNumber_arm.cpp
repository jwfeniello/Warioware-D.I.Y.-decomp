extern "C" {
void target_021de7d4(unsigned *, unsigned, unsigned), target_021debb4(char *),
    target_021deb70(char *, unsigned);
}

extern "C" void ov005_021debec_usa_FormatTransferNumber(char *dst,
                                                        unsigned capacity,
                                                        unsigned value,
                                                        unsigned count,
                                                        bool pad, bool ascii) {
  int leading;
  char *end;
  unsigned digits[10];
  if (count > 10) {
    dst[0] = 0;
  } else {
    end = dst + capacity;
    leading = 1;
    target_021de7d4(digits, count, value);
    for (unsigned i = 0; i < count && dst < end; i++) {
      if (!(digits[count - 1 - i]) && leading && i != count - 1) {
        if (pad) {
          target_021debb4(dst);
          dst += 3;
        }
      } else {
        if (ascii)
          *dst++ = 48 + (digits[count - 1 - i]);
        else {
          target_021deb70(dst, (digits[count - 1 - i]));
          dst += 3;
        }
        leading = 0;
      }
    }
    if (dst >= end)
      dst = end - 1;
    while (dst < end)
      *dst++ = 0;
  }
}
