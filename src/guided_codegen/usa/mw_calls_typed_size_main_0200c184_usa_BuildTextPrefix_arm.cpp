typedef unsigned char u8;
struct Text {
  const u8 *source;
  u8 *buffer;
};
extern "C" {
u8 *target_02002730(unsigned, int);
void target_0200274c(void *), target_020a8c44(void *, const void *, unsigned);
int target_020011ec(const u8 *);
}

extern "C" u8 *main_0200c184_usa_BuildTextPrefix(Text *text, const u8 *p,
                                                 int count) {
  if (text->buffer) {
    target_0200274c(text->buffer);
    text->buffer = 0;
  }
  text->source = p;
  text->buffer = target_02002730(4096, 0);
  u8 *out = text->buffer;
  *out = 0;
  if (count <= 0)
    return text->buffer;
  while (*p) {
    if (*p == 26) {
      int len = (signed char)p[1];
      target_020a8c44(out, p, len);
      p += len;
      out += len;
      *out = 0;
    } else {
      int len = target_020011ec(p);
      target_020a8c44(out, p, len);
      p += len;
      out += len;
      *out = 0;
      if (--count <= 0)
        break;
    }
  }
  return text->buffer;
}
