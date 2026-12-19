/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindTextLine ov005_021de820_usa_FindTransferTextLine
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
extern "C" int GetUtf8SequenceLength(const char *text);

/* The start of line `line` (0 the first) of a UTF-8 text of `length` bytes,
 * or the whole text when it has fewer lines. The text files of the store
 * (a challenge's theme) keep one value a line. */
extern "C" const char *FindTextLine(const char *text, int length, int line) {
  if (!text || line <= 0)
    return text;
  const char *start = text;
  const char *end = text + length;
  int n = 0;
  for (;;) {
    if (text >= end)
      return start;
    if (n == line || !*text)
      break;
    if (*text == '\n')
      n++;
    text += GetUtf8SequenceLength(text);
  }
  return text;
}
