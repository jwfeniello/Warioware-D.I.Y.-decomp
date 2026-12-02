typedef unsigned char u8;
extern "C" {
unsigned target_020ab40c(const u8 *);
int target_020011ec(const u8 *);
}

extern "C" void main_02031964_usa_CopyNameWithCyclingSuffix(void *context,
                                                            const u8 *src,
                                                            u8 *dst,
                                                            int cycle) {
  if (!cycle) {
    for (int i = 0; i < 19; i++)
      *dst++ = *src++;
    return;
  }
  unsigned length = target_020ab40c(src);
  if (length >= 2 && (src + length)[-1] >= 128 && (src + length)[-1] < 143 &&
      (src + length)[-2] == 0xdc) {
    for (unsigned i = 0; i < length - 1; i++)
      *dst++ = *src++;
    *dst = *src;
    ++*dst;
    if (*dst >= 143)
      *dst = 128;
    ++dst;
  } else {
    for (int i = 0; i < 8; i++) {
      int bytes = target_020011ec(src);
      if (!bytes)
        break;
      for (int j = 0; j < bytes; j++)
        *dst++ = *src++;
    }
    dst[0] = 0xdc;
    dst[1] = 128;
    dst += 2;
  }
  *dst = 0;
}
