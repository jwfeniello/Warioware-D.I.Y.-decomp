extern "C" {
const char *target_0200c3cc(void *, int);
char *target_020ab4f0(char *, const char *, unsigned);
}

extern "C" char *main_0200c404_usa_CopyUppercaseMessage(void *bank, char *out,
                                                        unsigned cap, int id) {
  const char *src = target_0200c3cc(bank, id);
  if (!src)
    return 0;
  if (!cap)
    return 0;
  target_020ab4f0(out, src, cap - 1);
  for (char *p = out; *p; ++p) {
    int ch = *p;
    if (ch >= 97 && ch <= 122)
      *p = ch - 32;
    else if (ch == 0xc3) {
      int next = p[1];
      if (next == 0xb4 || next == 0xb6 || (unsigned)(next - 0xb9) <= 3)
        p[1] = next - 32;
    } else if (ch == 0xc5 && p[1] == 0x93)
      p[1] -= 16;
  }
  return out;
}
