typedef unsigned char u8;
extern "C" {
const char *target_021de820(const char *, int, int);
int target_020011ec(const char *);
void target_021de888(int *, int *, int *, const char *);
}
static inline const char *findComma(const char *p) {
  if (!p)
    return 0;
  const char *end = p + 221;
  for (;;) {
    if (p >= end || !*p)
      break;
    if (*p == 44)
      return p;
    p += target_020011ec(p);
  }
  return 0;
}

extern "C" void ov005_021efdc0_usa_ReadTransferDateField(u8 *s, int type,
                                                         int *year, int *month,
                                                         int *day,
                                                         const char *p) {
  int line = 0, second = 0;
  switch (type) {
  case 0:
    break;
  case 1:
    second = 1;
    break;
  case 2:
    line = 1;
    break;
  case 3:
    second = line = 1;
    break;
  }
  p = target_021de820(p, 221, line);
  if (second) {
    p = findComma(p);
    if (p)
      ++p;
  }
  target_021de888(year, month, day, p);
}
