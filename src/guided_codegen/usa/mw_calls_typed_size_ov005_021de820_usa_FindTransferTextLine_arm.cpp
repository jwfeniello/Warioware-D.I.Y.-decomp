extern "C" int target_020011ec(const char *);

extern "C" const char *
ov005_021de820_usa_FindTransferTextLine(const char *p, int length, int line) {
  if (!p || line <= 0)
    return p;
  const char *start = p;
  const char *end = p + length;
  int n = 0;
  for (;;) {
    if (p >= end)
      return start;
    if (n == line || !*p)
      break;
    if (*p == 10)
      n++;
    p += target_020011ec(p);
  }
  return p;
}
