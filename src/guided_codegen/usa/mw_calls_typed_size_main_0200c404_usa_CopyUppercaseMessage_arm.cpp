/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyUppercaseMessage main_0200c404_usa_CopyUppercaseMessage
#define GetMessageString target_0200c3cc
#define strncpy target_020ab4f0
/* NAMES END */
extern "C" {
const char *GetMessageString(void *, int);
char *strncpy(char *, const char *, unsigned);
}

extern "C" char *CopyUppercaseMessage(void *bank, char *out,
                                                        unsigned cap, int id) {
  const char *src = GetMessageString(bank, id);
  if (!src)
    return 0;
  if (!cap)
    return 0;
  strncpy(out, src, cap - 1);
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
