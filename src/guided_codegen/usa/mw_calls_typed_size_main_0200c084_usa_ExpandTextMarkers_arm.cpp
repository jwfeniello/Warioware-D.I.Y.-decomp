typedef unsigned char u8;
struct Text {
  const u8 *source;
  u8 *buffer;
  const u8 *replacements[17];
};
extern "C" {
u8 *target_02002730(unsigned, int);
void target_0200274c(void *), target_020a8c44(void *, const void *, unsigned);
int target_020011ec(const u8 *);
}
extern "C" {
unsigned target_020ab40c(const u8 *);
u8 *target_020ab428(u8 *, const u8 *);
void *target_020ab4f0(void *, const void *, unsigned);
}

extern "C" u8 *main_0200c084_usa_ExpandTextMarkers(Text *text, const u8 *p) {
  if (text->buffer) {
    target_0200274c(text->buffer);
    text->buffer = 0;
  }
  text->source = p;
  u8 *out = text->buffer = target_02002730(4096, 0);
  *out = 0;
  while (*p) {
    if (*p == 26) {
      const u8 *code = p;
      int len = (signed char)p[1];
      p += len;
      if (code[2] == 254) {
        int index = code[3];
        if (index >= 0 && index < 17 && text->replacements[index]) {
          target_020ab428(out, text->replacements[index]);
          out += target_020ab40c(text->replacements[index]);
          *out = 0;
        }
      } else {
        target_020a8c44(out, code, len);
        out += len;
        *out = 0;
      }
    } else {
      int len = target_020011ec(p);
      target_020ab4f0(out, p, len);
      p += len;
      out += len;
      *out = 0;
    }
  }
  return text->buffer;
}
