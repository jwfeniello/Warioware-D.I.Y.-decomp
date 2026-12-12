/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTransferDateField ov005_021efdc0_usa_ReadTransferDateField
#define FindTransferTextLine target_021de820
#define GetUtf8SequenceLength target_020011ec
#define ParseTransferDate target_021de888
/* NAMES END */
typedef unsigned char u8;
extern "C" {
const char *FindTransferTextLine(const char *, int, int);
int GetUtf8SequenceLength(const char *);
void ParseTransferDate(int *, int *, int *, const char *);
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
    p += GetUtf8SequenceLength(p);
  }
  return 0;
}

extern "C" void ReadTransferDateField(u8 *s, int type,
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
  p = FindTransferTextLine(p, 221, line);
  if (second) {
    p = findComma(p);
    if (p)
      ++p;
  }
  ParseTransferDate(year, month, day, p);
}
