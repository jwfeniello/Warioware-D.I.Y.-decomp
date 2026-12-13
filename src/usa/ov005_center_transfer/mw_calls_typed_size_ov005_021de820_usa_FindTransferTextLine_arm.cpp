/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindTransferTextLine ov005_021de820_usa_FindTransferTextLine
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
extern "C" int GetUtf8SequenceLength(const char *);

extern "C" const char *
FindTransferTextLine(const char *p, int length, int line) {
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
    p += GetUtf8SequenceLength(p);
  }
  return p;
}
